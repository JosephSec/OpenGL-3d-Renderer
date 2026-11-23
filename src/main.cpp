#include <System.hpp>
#include <User.hpp>

#include <Renderer/Core.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Skybox.hpp>
#include <Renderer/Core/Camera.hpp>
#include <Renderer/Core/Light.hpp>
#include <Renderer/Utils/MeshCreator.hpp>

#include <UI/Core.hpp>
#include <UI/Elements/Square.hpp>
#include <UI/Elements/Button.hpp>
#include <UI/Elements/Text.hpp>
#include <UI/Graph.hpp>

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

static Renderer::Texture SFImageToTexture(const std::filesystem::path &_imgFile) {
  Renderer::Texture tex;

  sf::Image image;
  if(image.loadFromFile(_imgFile) == false) {
    std::cout << "[SFImageToTexture ERROR]: file was not found or could not be opened\n";
    return Renderer::Texture();
  }

  tex = Renderer::Texture({image.getSize().x,image.getSize().y}, GL_RGBA8, 1);
  tex.uploadImage(image.getPixelsPtr(), GL_RGBA, GL_UNSIGNED_BYTE, 0);

  return tex;
}

static std::vector<Renderer::Mesh> meshes;
static std::map<std::string, Renderer::Shader> shaders;
static std::map<std::string, Renderer::Texture> textures;
static std::vector<Renderer::RenderCommand> renderCommands;
static Renderer::Camera *camera = nullptr;
static Renderer::Skybox skybox;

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


static GLuint fbo, vao;
static Renderer::Texture colorTex, depthTex;
static glm::ivec2 postSize;
static void resizePost(const glm::ivec2 _size) {
  postSize = _size;

  colorTex = Renderer::Texture(postSize, GL_RGBA8, 1);
  depthTex = Renderer::Texture(postSize, GL_DEPTH_COMPONENT24, 1);

  glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT0, colorTex.getID(), 0);
  glNamedFramebufferTexture(fbo, GL_DEPTH_ATTACHMENT,  depthTex.getID(), 0);
  if(glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    std::cout << "[POST PROCESS ERROR]: Post process framebuffer is incomplete\n";
  }
}
static void initPost(const glm::ivec2 _size) {
  glCreateFramebuffers(1, &fbo);
  glCreateVertexArrays(1, &vao);

  resizePost(_size);
}
static void beginPost() {
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glViewport(0,0, postSize.x,postSize.y);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
static void endPost(Renderer::Shader *_shader, Renderer::Camera *_camera, float _t) {
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0,0, Renderer::Core::windowSize.x, Renderer::Core::windowSize.y);
  glDisable(GL_DEPTH_TEST);

  colorTex.bindUnit(1);
  depthTex.bindUnit(2);

  _shader->use();
  _shader->setUniform("uColor", 1);
  _shader->setUniform("uDepth", 2);
  _shader->setUniform("uViewSize", glm::vec2{Renderer::Core::windowSize});
  _shader->setUniform("uCameraWorldPos", _camera->transform.position);
  _shader->setUniform("uTime", _t);

  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 3);

  glEnable(GL_DEPTH_TEST);
}

static Renderer::Texture whiteTex;
static Renderer::Texture earthTex;

static bool wireframeMode = false;
static bool doPost = false;
static bool normalView = false;
static bool uvView = false;
static void init_renderer() {
  Renderer::Core::init(true);
  Renderer::Core::window->setActive(true);
  initPost(Renderer::Core::windowSize);

  shaders["Unlit"] = Renderer::Shader("Unlit");
  shaders["Lit"] = Renderer::Shader("Lit");
  shaders["Grass"] = Renderer::Shader("Grass");
  shaders["PostProcess"] = Renderer::Shader("PostProcess");
  shaders["Skybox"] = Renderer::Shader("Skybox");

  camera = new Renderer::Camera();
  camera->farPlane = 1000;
  camera->fov = 90;

  skybox();
  skybox.loadFromFolder(System::PATH+"/assets/textures/skyboxs/OvercastSunset");

  whiteTex = Renderer::Texture({1,1}, GL_RGBA8, 1);
  std::vector<float> pixels = {1,1,1,1};
  whiteTex.uploadImage(pixels.data(), GL_RGBA, GL_FLOAT, 0);
  whiteTex.bindUnit(10);

  LoadMeshShowcase();
}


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
  sidePanel = new UI::Square({0.f, BAR_H}, {WIN_W, 350.f}, C_BG);
  sidePanel->setParent(&UI::Core::baseElement);

  // ── CONTROLS section ──────────────────────────────────────────────────────
  UI::Text *ctrlSecHdr = new UI::Text(UI::Core::font, {12.f, 8.f}, {WIN_W - 24.f, 14.f}, "CONTROLS", C_MUTED);
  ctrlSecHdr->setAutoFit(false);
  ctrlSecHdr->setCharacterSize(11);
  ctrlSecHdr->setParent(sidePanel);

  const float RS  = 26.f;
  const float RS2 = RS  + ROW_H + 1.f;  // 57
  const float RS3 = RS2 + ROW_H + 1.f;  // 88
  const float RS4 = RS3 + ROW_H + 1.f;  // 119
  const float RS5 = RS4 + ROW_H + 1.f;  // 150

  // Wireframe
  UI::Text *wireframeText = new UI::Text(UI::Core::font, {12.f, RS + 5.f}, {WIN_W - 48.f, 20.f}, "Wireframe", C_LABEL);
  wireframeText->setAutoFit(false);
  wireframeText->setCharacterSize(14);
  wireframeText->setParent(sidePanel);

  UI::ToggleButton *wireframeButton = new UI::ToggleButton({12.f, RS + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
  wireframeButton->setParent(sidePanel);
  wireframeButton->setAnchorPosition(UI::Allignment::TopRight);
  wireframeButton->attachState(&wireframeMode);
  wireframeButton->setPressEvent([](UI::Button*) -> bool { return true; });
  wireframeButton->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(wireframeButton);

  (new UI::Square({0.f, RS + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);

  // Post Process
  UI::Text *postText = new UI::Text(UI::Core::font, {12.f, RS2 + 5.f}, {WIN_W - 48.f, 20.f}, "Post Process", C_LABEL);
  postText->setAutoFit(false);
  postText->setCharacterSize(14);
  postText->setParent(sidePanel);

  UI::ToggleButton *postButton = new UI::ToggleButton({12.f, RS2 + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
  postButton->setParent(sidePanel);
  postButton->setAnchorPosition(UI::Allignment::TopRight);
  postButton->attachState(&doPost);
  postButton->setPressEvent([](UI::Button*) -> bool { return true; });
  postButton->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(postButton);

  (new UI::Square({0.f, RS2 + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);

  // Paused
  UI::Text *pausedText = new UI::Text(UI::Core::font, {12.f, RS3 + 5.f}, {WIN_W - 48.f, 20.f}, "Paused", C_LABEL);
  pausedText->setAutoFit(false);
  pausedText->setCharacterSize(14);
  pausedText->setParent(sidePanel);

  UI::ToggleButton *pausedButton = new UI::ToggleButton({12.f, RS3 + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
  pausedButton->setParent(sidePanel);
  pausedButton->setAnchorPosition(UI::Allignment::TopRight);
  pausedButton->attachState(&paused);
  pausedButton->setPressEvent([](UI::Button*) -> bool { return true; });
  pausedButton->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(pausedButton);

  (new UI::Square({0.f, RS3 + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);

  // Normal View
  UI::Text *normalViewText = new UI::Text(UI::Core::font, {12.f, RS4 + 5.f}, {WIN_W - 48.f, 20.f}, "Normal View", C_LABEL);
  normalViewText->setAutoFit(false);
  normalViewText->setCharacterSize(14);
  normalViewText->setParent(sidePanel);

  UI::ToggleButton *normalViewButton = new UI::ToggleButton({12.f, RS4 + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
  normalViewButton->setParent(sidePanel);
  normalViewButton->setAnchorPosition(UI::Allignment::TopRight);
  normalViewButton->attachState(&normalView);
  normalViewButton->setPressEvent([](UI::Button*) -> bool { return true; });
  normalViewButton->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(normalViewButton);

  (new UI::Square({0.f, RS4 + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);

  // UV View
  UI::Text *uvViewText = new UI::Text(UI::Core::font, {12.f, RS5 + 5.f}, {WIN_W - 48.f, 20.f}, "UV View", C_LABEL);
  uvViewText->setAutoFit(false);
  uvViewText->setCharacterSize(14);
  uvViewText->setParent(sidePanel);

  UI::ToggleButton *uvViewButton = new UI::ToggleButton({12.f, RS5 + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
  uvViewButton->setParent(sidePanel);
  uvViewButton->setAnchorPosition(UI::Allignment::TopRight);
  uvViewButton->attachState(&uvView);
  uvViewButton->setPressEvent([](UI::Button*) -> bool { return true; });
  uvViewButton->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(uvViewButton);

  // LIVE section
  const float SB = RS5 + ROW_H;  // 149
  (new UI::Square({0.f, SB}, {WIN_W, 3.f}, C_SECDIV))->setParent(sidePanel);

  UI::Text *liveHdr = new UI::Text(UI::Core::font, {12.f, SB + 5.f}, {WIN_W - 24.f, 14.f}, "LIVE", C_MUTED);
  liveHdr->setAutoFit(false);
  liveHdr->setCharacterSize(11);
  liveHdr->setParent(sidePanel);

  speedText = new UI::Text(UI::Core::font, {12.f, SB + 22.f}, {WIN_W - 24.f, 22.f}, "Speed:  100%", C_LABEL);
  speedText->setAutoFit(false);
  speedText->setCharacterSize(14);
  speedText->setParent(sidePanel);

  // ── Section separator ──────────────────────────────────────────────────────
  const float PERF_Y = SB + 44.f;  // 162
  (new UI::Square({0.f, PERF_Y}, {WIN_W, 5.f}, C_TITLE))->setParent(sidePanel);

  // ── PERFORMANCE section ───────────────────────────────────────────────────
  const float PS = PERF_Y + 5.f;  // 167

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

  // Graph bg — render loop draws LineGraph at PS + 88 = 255 relative to panel
  (new UI::Square({12.f, PS + 88.f}, {WIN_W - 24.f, 86.f}, sf::Color{8, 12, 20, 255}))->setParent(sidePanel);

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

  // Panel visibility toggle
  UI::ToggleButton *barPanelBtn = new UI::ToggleButton({90.f, 4.f}, {20.f, 20.f}, C_ON, sf::Color{30, 38, 60, 255});
  barPanelBtn->setParent(topBar);
  barPanelBtn->attachState(&panelVisible);
  // Visual only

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


  static Renderer::Light light(glm::vec3{-1.5f,1,-1.5f}, glm::vec4{1,1,1,1});

  shaders["Lit"].use();  
  const std::string prefix = "uLights[0].";
  shaders["Lit"].setUniform(prefix + "position", light.transform.position);
  shaders["Lit"].setUniform(prefix + "color", light.color);
  shaders["Lit"].setUniform(prefix + "radius", light.radius);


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

      if(event.is<sf::Event::Closed>()) Renderer::Core::window->close();
      else if(const auto *resized = event.getIf<sf::Event::Resized>()) {
        Renderer::Core::UpdateWindowSize();
        resizePost(Renderer::Core::windowSize);
      }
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
    t += System::deltaTime;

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
      } //Shader Uniforms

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
        shaders["Unlit"].use();
        shaders["Unlit"].setUniform("uNormalView", normalView);
        shaders["Unlit"].setUniform("uUVView", uvView);
        shaders["Lit"].use();
        shaders["Lit"].setUniform("uNormalView", normalView);
        shaders["Lit"].setUniform("uUVView", uvView);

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

      if(paused == false) UpdateMeshShowcase(System::deltaTime * (speed / 100.0f));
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

        if(doPost) beginPost();
        skybox.draw(&shaders["Skybox"], camera);

        ExecuteRenderCommands();

        { //Draw Lights
          glDisable(GL_DEPTH_TEST);
          Renderer::Mesh mesh = Renderer::MeshCreator::UVSphere(.1f, 8,8);
          Renderer::MeshCreator::SetMeshColor(mesh, light.color);

          Renderer::RenderCommand drawLight;
          drawLight.mesh = &mesh;
          drawLight.shader = &shaders["Unlit"];
          drawLight.transform = light.transform;
          drawLight.draw();
        } //Draw Lights

        if(doPost) endPost(&shaders["PostProcess"], camera, t);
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
          fpsGraph.draw(sf::FloatRect{{pos.x + 12.f, pos.y + 255.f}, {196.f, 86.f}},
                        sf::Color{50, 185, 255, 180});
        }

        Renderer::Core::window->popGLStates();
      } //UI


      Renderer::Core::display();
    } //Render
  }

  if(camera != nullptr) delete camera;
  Renderer::Core::end();

  glDeleteFramebuffers(1, &fbo);
  glDeleteVertexArrays(1, &vao);

  UI::Core::end();

  return 0;
}
