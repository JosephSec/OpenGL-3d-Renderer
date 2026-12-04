#include <System.hpp>
#include <User.hpp>

#include <Renderer/Core.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Skybox.hpp>
#include <Renderer/Core/PostProcess.hpp>
#include <Renderer/Core/Camera.hpp>
#include <Renderer/Core/Light.hpp>
#include <Renderer/Core/MeshRenderer.hpp>
#include <Renderer/Utils/MeshCreator.hpp>

#include <UI/Core.hpp>
#include <UI/Elements/Square.hpp>
#include <UI/Elements/Button.hpp>
#include <UI/Elements/Text.hpp>
#include <UI/Graph.hpp>

// #include <Engine/Core/GameObject.hpp>

#include <random>
#include <chrono>
#include <map>

#include <iostream>
#include <cstdio>

#include <windows.h>


namespace Renderer {
  class RenderCommand {
  public:
    void draw() const noexcept {
      if(mesh == nullptr || shader == nullptr) return;

      shader->use();
      shader->setUniform("uModel", transform.getModelMatrix());
      shader->setUniform("uInstanced", mesh->getIsInstanced());

      if(albedoTex != nullptr) {
        shader->setUniform("uAlbedoTex", 11);
        albedoTex->bindUnit(11);
      }
      else shader->setUniform("uAlbedoTex", 10);

      if(normalTex != nullptr) {
        shader->setUniform("uNormalTex", 12);
        normalTex->bindUnit(12);
      }
      else shader->setUniform("uNormalTex", 10);

      cullBackFace? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);

      mesh->use();
      mesh->draw(drawMode);
    }

    Mesh    *mesh      = nullptr;
    Shader  *shader    = nullptr;
    Texture *albedoTex = nullptr;
    Texture *normalTex = nullptr;
    Transform transform = Transform();
    GLenum drawMode = GL_TRIANGLES;
    bool cullBackFace = true;
  };
}


static std::vector<Renderer::Mesh> meshes;
static std::map<std::string, Renderer::Shader> shaders;
static std::map<std::string, Renderer::Texture> textures;
static std::vector<Renderer::RenderCommand> renderCommands;
static std::vector<Renderer::Light> lights;

static Renderer::Camera *camera = nullptr;
static Renderer::Skybox skybox;
static std::vector<glm::vec3> areas = {
  {0,0,0}, {7.5f,0,0}
};


static bool paused = false;
static int  speed  = 100; //percentage

static UI::Text   *speedText        = nullptr;
static UI::Text   *fpsText          = nullptr;
static UI::Text   *frameTimeText    = nullptr;
static UI::Square *topBar           = nullptr;
static UI::Square *sidePanel    = nullptr;
static float       panelX       = 0.f;
static bool        panelVisible = true;
static UI::LineGraph fpsGraph(120, 0.0f, 144.0f);

#include <Scenes.inl>

static void ExecuteRenderCommands() {
  for(const Renderer::RenderCommand &cmd : renderCommands) cmd.draw();
  glEnable(GL_CULL_FACE);
}


static bool s_borderless = false;
void ToggleBorderlessFullscreen(sf::RenderWindow &w) {
  static LONG_PTR prevStyle = 0;
  static RECT     prevRect{};

  HWND hwnd = w.getNativeHandle();

  if(!s_borderless) {
    // Save current state
    prevStyle = GetWindowLongPtr(hwnd, GWL_STYLE);
    GetWindowRect(hwnd, &prevRect);

    // Go borderless on the monitor the window is currently on
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    GetMonitorInfo(mon, &mi);

    SetWindowLongPtr(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    SetWindowPos(hwnd, HWND_TOP,
                 mi.rcMonitor.left, mi.rcMonitor.top,
                 mi.rcMonitor.right - mi.rcMonitor.left,
                 mi.rcMonitor.bottom - mi.rcMonitor.top,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
  }
  else {
    // Restore
    SetWindowLongPtr(hwnd, GWL_STYLE, prevStyle);
    SetWindowPos(hwnd, HWND_NOTOPMOST,
                 prevRect.left, prevRect.top,
                 prevRect.right - prevRect.left,
                 prevRect.bottom - prevRect.top,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
  }

  s_borderless = !s_borderless;
}

static Renderer::Texture whiteTex;
static Renderer::Texture earthTex;

static bool wireframeMode = false;
static bool doPost = false;
static bool normalView = false;
static bool uvView = false;
static bool depthView = false;
static void init_renderer() {
  Renderer::Core::init(true);
  Renderer::Core::window->setActive(true);

  shaders["Unlit"]       = Renderer::Shader("Unlit");
  shaders["Lit"]         = Renderer::Shader("Lit");
  shaders["Grass"]       = Renderer::Shader("Grass");
  shaders["PostProcess"] = Renderer::Shader("PostProcess");
  shaders["Skybox"]      = Renderer::Shader("Skybox");

  camera = new Renderer::Camera();
  camera->farPlane = 1000;
  camera->fov = 90;

  skybox();
  skybox.loadFromFolder(System::PATH+"/assets/textures/skyboxs/OvercastSunset");

  whiteTex = Renderer::Texture({1,1}, GL_RGBA8, 1);
  std::vector<float> pixels = {1,1,1,1};
  whiteTex.uploadImage(pixels.data(), GL_RGBA, GL_FLOAT, 0);
  whiteTex.bindUnit(10);

  LoadMinecraftScene();
}


static float graphPanelY = 255.f; // updated by init_ui, used in render loop
static UI::RectTransform *grabbedWindow    = nullptr;
static sf::Vector2f       windowGrabOffset = {0,0};
static void init_ui() {
  UI::Core::init(Renderer::Core::window, System::PATH+"/assets/Roboto.ttf");

  const sf::Color C_BG     = { 18,  22,  36, 240};
  const sf::Color C_DIV    = { 42,  60,  90, 180};
  const sf::Color C_SECDIV = { 50,  70, 110, 255};
  const sf::Color C_TITLE  = { 35,  55, 100, 255};
  const sf::Color C_LABEL  = {200, 215, 235, 255};
  const sf::Color C_MUTED  = { 90, 110, 150, 200};
  const sf::Color C_ON     = { 50, 185, 255, 255};
  const sf::Color C_OFF    = { 85,  30,  30, 255};
  const sf::Color C_TOPBAR = { 25,  30,  48, 255};

  const float BAR_H = 28.f;
  const float WIN_W = 220.f;
  const float ROW_H = 30.f;

  // ══════════════════════════════════════════════════════════════════════════
  //  SIDE PANEL
  // ══════════════════════════════════════════════════════════════════════════

  // Each entry is {label, bool* target}. Add or remove rows here; layout
  // recalculates automatically.
  const std::vector<std::pair<std::string, bool*>> toggleRows = {
    { "Wireframe",    &wireframeMode },
    { "Post Process", &doPost        },
    { "Paused",       &paused        },
    { "Normal View",  &normalView    },
    { "UV View",      &uvView        },
    { "Depth View",   &depthView     },
  };

  const float CONTROLS_START = 26.f;
  const float SB    = CONTROLS_START + static_cast<float>(toggleRows.size()) * ROW_H;
  const float PERF_Y = SB + 44.f;
  const float PS    = PERF_Y + 5.f;
  graphPanelY       = PS + 88.f;  // keep in sync with the graph bg below

  const float panelHeight = graphPanelY + 86.f + 10.f;
  sidePanel = new UI::Square({0.f, BAR_H}, {WIN_W, panelHeight}, C_BG);
  sidePanel->setParent(&UI::Core::baseElement);

  // ── CONTROLS section header ───────────────────────────────────────────────
  UI::Text *ctrlSecHdr = new UI::Text(UI::Core::font, {12.f, 8.f}, {WIN_W - 24.f, 14.f}, "CONTROLS", C_MUTED);
  ctrlSecHdr->setAutoFit(false);
  ctrlSecHdr->setCharacterSize(11);
  ctrlSecHdr->setParent(sidePanel);

  // ── Toggle rows ───────────────────────────────────────────────────────────
  for(int i = 0; i < static_cast<int>(toggleRows.size()); i++) {
    const auto& [label, state] = toggleRows[i];
    const float rowY = CONTROLS_START + static_cast<float>(i) * ROW_H;

    UI::Text *rowText = new UI::Text(UI::Core::font, {12.f, rowY + 5.f}, {WIN_W - 48.f, 20.f}, label, C_LABEL);
    rowText->setAutoFit(false);
    rowText->setCharacterSize(14);
    rowText->setParent(sidePanel);

    UI::ToggleButton *btn = new UI::ToggleButton({12.f, rowY + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
    btn->setParent(sidePanel);
    btn->setAnchorPosition(UI::Allignment::TopRight);
    btn->attachState(state);
    btn->setPressEvent([](UI::Button*) -> bool { return true; });
    btn->setReleaseEvent([](UI::Button*) -> bool { return true; });
    UI::Core::buttons.push_back(btn);

    (new UI::Square({0.f, rowY + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);
  }

  // ── LIVE section ──────────────────────────────────────────────────────────
  (new UI::Square({0.f, SB}, {WIN_W, 3.f}, C_SECDIV))->setParent(sidePanel);

  UI::Text *liveHdr = new UI::Text(UI::Core::font, {12.f, SB + 5.f}, {WIN_W - 24.f, 14.f}, "LIVE", C_MUTED);
  liveHdr->setAutoFit(false);
  liveHdr->setCharacterSize(11);
  liveHdr->setParent(sidePanel);

  speedText = new UI::Text(UI::Core::font, {12.f, SB + 22.f}, {WIN_W - 24.f, 22.f}, "Speed:  100%", C_LABEL);
  speedText->setAutoFit(false);
  speedText->setCharacterSize(14);
  speedText->setParent(sidePanel);

  // ── PERFORMANCE section ───────────────────────────────────────────────────
  (new UI::Square({0.f, PERF_Y}, {WIN_W, 5.f}, C_TITLE))->setParent(sidePanel);

  UI::Text *perfSecHdr = new UI::Text(UI::Core::font, {12.f, PS + 3.f}, {WIN_W - 24.f, 14.f}, "PERFORMANCE", C_MUTED);
  perfSecHdr->setAutoFit(false);
  perfSecHdr->setCharacterSize(11);
  perfSecHdr->setParent(sidePanel);

  fpsText = new UI::Text(UI::Core::font, {12.f, PS + 20.f}, {WIN_W - 24.f, 20.f}, "FPS:  --", C_LABEL);
  fpsText->setAutoFit(false);
  fpsText->setCharacterSize(14);
  fpsText->setParent(sidePanel);

  frameTimeText = new UI::Text(UI::Core::font, {12.f, PS + 44.f}, {WIN_W - 24.f, 20.f}, "MS:  --", C_LABEL);
  frameTimeText->setAutoFit(false);
  frameTimeText->setCharacterSize(14);
  frameTimeText->setParent(sidePanel);

  (new UI::Square({0.f, PS + 68.f}, {WIN_W, 2.f}, C_DIV))->setParent(sidePanel);

  UI::Text *graphHdr = new UI::Text(UI::Core::font, {12.f, PS + 72.f}, {WIN_W - 24.f, 14.f}, "FRAME GRAPH", C_MUTED);
  graphHdr->setAutoFit(false);
  graphHdr->setCharacterSize(11);
  graphHdr->setParent(sidePanel);

  (new UI::Square({12.f, graphPanelY}, {WIN_W - 24.f, 86.f}, sf::Color{8, 12, 20, 255}))->setParent(sidePanel);

  fpsGraph.setTimerLength(0.05f);

  // ══════════════════════════════════════════════════════════════════════════
  //  TOP BAR  (created last → renders on top)
  // ══════════════════════════════════════════════════════════════════════════
  topBar = new UI::Square(
    {0.f, 0.f},
    {static_cast<float>(UI::Core::windowSize.x), BAR_H},
    C_TOPBAR
  );
  topBar->setParent(&UI::Core::baseElement);

  (new UI::Square({0.f, BAR_H - 1.f}, {9999.f, 1.f}, C_SECDIV))->setParent(topBar);

  UI::Text *barBrand = new UI::Text(UI::Core::font, {10.f, 0.f}, {70.f, BAR_H}, "ENGINE", C_ON);
  barBrand->setAutoFit(false);
  barBrand->setCharacterSize(13);
  barBrand->setAllignment(UI::Allignment::MiddleLeft);
  barBrand->setParent(topBar);

  UI::ToggleButton *barPanelBtn = new UI::ToggleButton({90.f, 4.f}, {20.f, 20.f}, C_ON, sf::Color{30, 38, 60, 255});
  barPanelBtn->setParent(topBar);
  barPanelBtn->attachState(&panelVisible);

  UI::Text *barPanelLbl = new UI::Text(UI::Core::font, {114.f, 0.f}, {60.f, BAR_H}, "Panel", C_LABEL);
  barPanelLbl->setAutoFit(false);
  barPanelLbl->setCharacterSize(13);
  barPanelLbl->setAllignment(UI::Allignment::MiddleLeft);
  barPanelLbl->setParent(topBar);

  UI::PushButton *barPanelWide = UI::Core::CreateButton<UI::PushButton>(
    sf::Vector2f{88.f, 2.f}, sf::Vector2f{90.f, 24.f}, sf::Color{0, 0, 0, 0});
  barPanelWide->setParent(topBar);
  barPanelWide->setPressEvent([](UI::Button*) -> bool {
    panelVisible = !panelVisible;
    return true;
  });
  barPanelWide->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(barPanelWide);
}


int main(int argc, char *argv[]) {
  System::init();
  init_renderer();
  init_ui();

  static std::vector<std::shared_ptr<Renderer::Mesh>> newMeshes;
  static std::map<std::string, std::shared_ptr<Renderer::Shader>> newShaders;
  static std::map<std::string, std::shared_ptr<Renderer::Texture>> newTextures;

  newMeshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube()));
  newShaders.insert({"Lit", std::make_shared<Renderer::Shader>("Lit")});
  newTextures.insert({"Dirt-Block", std::make_shared<Renderer::Texture>(System::PATH+"/assets/textures/dirt_block.png")});

  Renderer::MeshRenderer meshRenderer;
  meshRenderer.setMesh(newMeshes.back());
  meshRenderer.setShader(newShaders["Lit"]);
  meshRenderer.setTexture(Renderer::MeshRenderer::TextureType::Albedo, newTextures["Dirt-Block"]);

  { //Generate Chunk
    static const glm::ivec3 chunkSize = {16,16,16};
    std::vector<Renderer::Transform> instances;

    std::mt19937 gen(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<uint8_t> genBlock(0,1);
    for(int x = 0; x < chunkSize.x; x++) {
      for(int y = 0; y < chunkSize.y; y++) {
        for(int z = 0; z < chunkSize.z; z++) {
          int block = genBlock(gen);
          if(block == 0) continue;

          instances.push_back(Renderer::Transform{{x,y,z}});
        }
      }
    }

    meshRenderer.setTransforms(instances);
  } //Generate Chunk

  // Engine::GameObject gameObject;
  // Renderer::MeshRenderer meshRenderer;
  // meshRenderer.setMesh(&meshes[0]);
  // meshRenderer.setShader(&shaders["Lit"]);
  // meshRenderer.setTransform(Renderer::Transform({0,1,0}, glm::quat(), {2,1,2}));
  // meshRenderer.setTexture(Renderer::MeshRenderer::TextureType::Albedo, &textures["Dirt-Block"]);


  if constexpr(false) { //Flip Images Horizontaly
    const std::vector<std::filesystem::path> files = {
      System::PATH+"/assets/textures/space/earth/day.jpg",
      System::PATH+"/assets/textures/space/moon.jpg",
      System::PATH+"/assets/textures/space/sun.jpg",
      System::PATH+"/assets/textures/space/mercury.jpg",
      System::PATH+"/assets/textures/space/mercury.jpg",
      System::PATH+"/assets/textures/space/mars.jpg",
      System::PATH+"/assets/textures/space/jupiter.jpg",
      System::PATH+"/assets/textures/space/saturn.jpg"
    };

    for(const auto file : files) {
      sf::Image image;
      if(image.loadFromFile(file) == false) {
        std::cout << "Failed (" << file.string() << ")\n";
        continue;
      }

      image.flipHorizontally();
      image.saveToFile(file);
    }
  } //Flip Images Horizontaly


  while(Renderer::Core::window->isOpen()) {
    while(const auto &eventOpt = Renderer::Core::window->pollEvent()) {
      const auto &event = *eventOpt;

      if(event.is<sf::Event::Closed>()) {
        Renderer::Core::window->close();

        if(camera != nullptr) delete camera;
        Renderer::Core::end();

        UI::Core::end();
      }
      else if(const auto *resized = event.getIf<sf::Event::Resized>()) Renderer::Core::UpdateWindowSize();
      else if(event.is<sf::Event::FocusLost>()) User::HandleFocusLost();

      else if(const auto *keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        User::HandleKeyPressed(keyPressed);
        if(keyPressed->code == sf::Keyboard::Key::F1) {
          wireframeMode = !wireframeMode;
          glPolygonMode(GL_FRONT_AND_BACK, wireframeMode? GL_LINE : GL_FILL);
        }
        else if(keyPressed->code == sf::Keyboard::Key::F2) doPost = !doPost;
        else if(keyPressed->code == sf::Keyboard::Key::F3) paused = !paused;

        else if(keyPressed->code == sf::Keyboard::Key::F11) ToggleBorderlessFullscreen(*Renderer::Core::window);
      }
      else if(const auto *mouseButtonPressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        User::HandleMouseButtonPressed(mouseButtonPressed);
      }
      else if(const auto *mouseButtonReleased = event.getIf<sf::Event::MouseButtonReleased>()) User::HandleMouseButtonReleased(mouseButtonReleased);
      else if(const auto *mouseWheelScroll = event.getIf<sf::Event::MouseWheelScrolled>()) {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
          speed += mouseWheelScroll->delta;
          speed = std::clamp(speed, 0, 200);
        }
      }
    }

    static float t = 0;
    if(paused == false) t += System::deltaTime;

    { //Update
      System::update();

      User::Cursor::lockState = User::CursorLockMode::None;
      if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && Renderer::Core::window->hasFocus()) { //Camera Control
        static constexpr float slowModeSpeed = 1;
        static constexpr float defaultModeSpeed = 25;
        static constexpr float fastModeSpeed = 40;

        User::Cursor::lockState = User::CursorLockMode::Locked;

        glm::vec3 moveDir = glm::vec3(0);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) moveDir -= glm::vec3(0,0,1);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) moveDir -= glm::vec3(1,0,0);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) moveDir += glm::vec3(0,0,1);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) moveDir += glm::vec3(1,0,0);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) moveDir -= glm::vec3(0,1,0);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) moveDir += glm::vec3(0,1,0);
        if(glm::length(moveDir) != 0) {
          float speed = System::deltaTime;
          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) speed *= fastModeSpeed;
          else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)) speed *= slowModeSpeed;
          else speed *= defaultModeSpeed;

          camera->transform.position += (camera->transform.rotation * glm::normalize(moveDir)) * speed;
        }

        if(glm::length(glm::vec2(User::Cursor::delta)) != 0) {
          const glm::vec2 lookDelta = -glm::vec2(User::Cursor::delta) * System::deltaTime;

          const glm::quat pitch = glm::angleAxis(lookDelta.y, glm::vec3(1,0,0));
          const glm::quat yaw = glm::angleAxis(lookDelta.x, glm::vec3(0,1,0));
          camera->transform.rotation = glm::normalize(yaw * camera->transform.rotation * pitch);
        }
      } //Camera Control

      { //Shader Uniforms
        const glm::mat4 projMat = camera->getProjectionMatrix(Renderer::Core::windowSize);
        const glm::mat4 viewMat = camera->getViewMatrix();

        for(const auto &[name, shader] : shaders) {
          shader.use();
          shader.setUniform("uProj", projMat);
          shader.setUniform("uView", viewMat);
        }

        for(const auto &[name, shader] : newShaders) {
          shader->use();
          shader->setUniform("uProj", projMat);
          shader->setUniform("uView", viewMat);
        }
      } //Shader Uniforms

      { //Lighting
        shaders["Lit"].use();
        for(int i = 0; i < lights.size(); i++) {
          const std::string prefix = "uLights[" + std::to_string(i) + "].";
          shaders["Lit"].setUniform(prefix + "position", lights[i].transform.position);
          shaders["Lit"].setUniform(prefix + "color", lights[i].color);
          shaders["Lit"].setUniform(prefix + "radius", lights[i].radius);
        }

        shaders["Grass"].use();
        for(int i = 0; i < lights.size(); i++) {
          const std::string prefix = "uLights[" + std::to_string(i) + "].";
          shaders["Grass"].setUniform(prefix + "position", lights[i].transform.position);
          shaders["Grass"].setUniform(prefix + "color", lights[i].color);
          shaders["Grass"].setUniform(prefix + "radius", lights[i].radius);
        }

        newShaders["Lit"]->use();
        for(int i = 0; i < lights.size(); i++) {
          const std::string prefix = "uLights[" + std::to_string(i) + "].";
          newShaders["Lit"]->setUniform(prefix + "position", lights[i].transform.position);
          newShaders["Lit"]->setUniform(prefix + "color", lights[i].color);
          newShaders["Lit"]->setUniform(prefix + "radius", lights[i].radius);
        }
      } //Lighting

      if(grabbedWindow != nullptr) {
        const sf::Vector2f mousePos = sf::Vector2f{
          static_cast<float>(User::Cursor::position.x),
          static_cast<float>(User::Cursor::position.y)
        };
        grabbedWindow->setPosition(mousePos + windowGrabOffset);
      }

      User::update();
      UI::Core::update(System::deltaTime);

      { // Live UI updates
        static int renderMode = 0;
        static bool* renderModes[3] = {&normalView, &uvView, &depthView};

        int nextMode = 0;
        for(int i = 0; i < 3; i++) {
          if((*renderModes[i]) == false || (i + 1) == renderMode) continue;

          nextMode = i + 1;
          break;
        }

        if(nextMode == 0 && renderMode > 0 && (*renderModes[renderMode - 1])) nextMode = renderMode;

        if(nextMode != renderMode) {
          renderMode = nextMode;
          for(int i = 0; i < 3; i++) (*renderModes[i]) = ((i + 1) == renderMode);
        }

        shaders["PostProcess"].use();
        shaders["PostProcess"].setUniform("uRenderMode", renderMode);
        shaders["PostProcess"].setUniform("uDoPost", doPost);

        const float fps = (System::deltaTime > 0.0f) ? (1.0f / System::deltaTime) : 0.0f;
        if(speedText)     speedText->setString("Speed:  " + std::to_string(speed) + "%");
        if(fpsText)       fpsText->setString("FPS:  " + std::to_string(static_cast<int>(fps)));
        if(frameTimeText) {
          char buf[32];
          snprintf(buf, sizeof(buf), "MS:  %.2f", System::deltaTime * 1000.0f);
          frameTimeText->setString(buf);
        }
        if(topBar) topBar->setSize({static_cast<float>(UI::Core::windowSize.x), 28.f});
        fpsGraph.update(fps, System::deltaTime);

        // Slide panel animation
        const float targetX = panelVisible ? 0.f : -220.f;
        panelX += (targetX - panelX) * std::min(1.f, System::deltaTime * 12.f);
        if(sidePanel) sidePanel->setPosition({panelX, 28.f});
      } // Live UI updates

      if(paused == false) {
        UpdateMinecraftScene(System::deltaTime * (speed / 100.0f));
      }
    } //Update
    { //Render
      Renderer::Core::clear();

      { //Scene
        { //GL Init
          glEnable(GL_DEPTH_TEST);
          glDepthMask(GL_TRUE);
          glDepthFunc(GL_LESS);

          glEnable(GL_CULL_FACE);
          glCullFace(GL_BACK);
          glFrontFace(GL_CW);
          glDisable(GL_BLEND);

          glEnable(GL_BLEND);
          glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

          glPolygonMode(GL_FRONT_AND_BACK, wireframeMode? GL_LINE : GL_FILL);
        } //GL Init

        Renderer::PostProcess::start();
        if(normalView == false && uvView == false) skybox.draw(&shaders["Skybox"], camera);

        // ExecuteRenderCommands();
        meshRenderer.draw();

        Renderer::PostProcess::finish(&shaders["PostProcess"], camera, t);

        { //Draw Lights
          GLint polygonMode[2];
          glGetIntegerv(GL_POLYGON_MODE, polygonMode);
          glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

          glDisable(GL_DEPTH_TEST);
          Renderer::Mesh mesh = Renderer::MeshCreator::UVSphere(.1f, 8,8);

          Renderer::RenderCommand drawLight;
          drawLight.mesh = &mesh;
          drawLight.shader = &shaders["Unlit"];

          for(const Renderer::Light &light : lights) {
            Renderer::MeshCreator::SetMeshColor(mesh, light.color);

            drawLight.transform = light.transform;
            drawLight.draw();
          }

          glPolygonMode(GL_FRONT_AND_BACK, polygonMode[1]);
        } //Draw Lights
      } //Scene
      { //UI
        { //GL Init
          glBindVertexArray(0);
          glBindBuffer(GL_ARRAY_BUFFER, 0);
          glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
          glUseProgram(0);

          glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

          Renderer::Core::window->pushGLStates();
        } //GL Init

        UI::Core::draw();

        // Draw performance graph — PS=167, graph bg at PS+88=255
        if(sidePanel != nullptr && panelX > -219.f) {
          const sf::Vector2f pos = sidePanel->getLocalPosition();
          fpsGraph.draw(sf::FloatRect{{pos.x + 12.f, pos.y + graphPanelY}, {196.f, 86.f}},
              sf::Color{50, 185, 255, 180});
        }

        Renderer::Core::window->popGLStates();
      } //UI

      Renderer::Core::display();
    } //Render
  }

  return 0;
}
