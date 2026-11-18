#include <System.hpp>
#include <User.hpp>

#include <Renderer/Core.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Skybox.hpp>
#include <Renderer/Component/Camera.hpp>
#include <Renderer/Utils/MeshCreator.hpp>

#include <UI/Core.hpp>
#include <UI/Elements/Square.hpp>
#include <UI/Elements/Button.hpp>
#include <UI/Elements/Text.hpp>

#include <random>
#include <chrono>
#include <map>

#include <iostream>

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
static int speed = 100; //percentage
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
static void init_renderer() {
  Renderer::Core::init(true);
  Renderer::Core::window->setActive(true);
  initPost(Renderer::Core::windowSize);

  shaders["Unlit"] = Renderer::Shader("Unlit");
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


static bool windowActive = false;
static UI::RectTransform *grabbedWindow = nullptr;
static sf::Vector2f windowGrabOffset = {0,0};
static void init_ui() {
  UI::Core::init(Renderer::Core::window, System::PATH+"/assets/Roboto.ttf");


  UI::Square *windowSquare; {
    windowSquare = new UI::Square({25,25}, {200,300}, {50,50,50,255});
    windowSquare->setParent(&UI::Core::baseElement);
  }

  UI::PushButton *titleBarButton; {
    titleBarButton = UI::Core::CreateButton<UI::PushButton>(sf::Vector2f{0,5}, sf::Vector2f{190,15}, sf::Color{100,100,100,255});
    titleBarButton->setParent(windowSquare);
    titleBarButton->setAnchorPosition(UI::Allignment::TopMiddle);
    titleBarButton->setPressEvent([&](UI::Button *b) -> bool {
      std::cout << "Title Bar Pressed\n";

      grabbedWindow = b->getParentRect();
      windowGrabOffset = grabbedWindow->getLocalPosition() - sf::Vector2f{
        static_cast<float>(User::Cursor::position.x),
        static_cast<float>(User::Cursor::position.y)
      };
      return true;
    });
    titleBarButton->setReleaseEvent([&](UI::Button *b) -> bool {
      std::cout << "Title Bar Released\n";
      grabbedWindow = nullptr;
      return true;
    }, false);
  }

  UI::Text *wireframeText; {
    wireframeText = new UI::Text(UI::Core::font, {10,30}, {150,15}, "Wireframe View", sf::Color::White);
    wireframeText->setAutoFit(false);
    wireframeText->setCharacterSize(17);
    wireframeText->setParent(windowSquare);
  }
  UI::ToggleButton *wireframeButton; {
    wireframeButton = new UI::ToggleButton({10,30}, {20,20}, sf::Color::Green, sf::Color::Red);
    wireframeButton->setParent(windowSquare);
    wireframeButton->setAnchorPosition(UI::Allignment::TopRight);
    wireframeButton->attachState(&wireframeMode);
    wireframeButton->setPressEvent([](UI::Button *b) -> bool {
      std::cout << "Wireframe Button Pressed\n";
      return true;
    });
    wireframeButton->setReleaseEvent([](UI::Button *b) -> bool {
      std::cout << "Wireframe Button Released\n";
      return true;
    });

    UI::Core::buttons.push_back(wireframeButton);
  }

  UI::Text *postProcessText; {
    postProcessText = new UI::Text(UI::Core::font, {10,60}, {150,15}, "Post Processing", sf::Color::White);
    postProcessText->setAutoFit(false);
    postProcessText->setCharacterSize(17);
    postProcessText->setParent(windowSquare);
  }
  UI::ToggleButton *postProcessButton; {
    postProcessButton = new UI::ToggleButton({10,60}, {20,20}, sf::Color::Green, sf::Color::Red);
    postProcessButton->setParent(windowSquare);
    postProcessButton->setAnchorPosition(UI::Allignment::TopRight);
    postProcessButton->attachState(&doPost);
    postProcessButton->setPressEvent([&](UI::Button *b) -> bool {
      std::cout << "Post Process Button Pressed\n";
      return true;
    });
    postProcessButton->setReleaseEvent([](UI::Button *b) -> bool {
      std::cout << "Post Process Button Released\n";
      return true;
    });

    UI::Core::buttons.push_back(postProcessButton);
  }

  UI::Text *pausedText; {
    pausedText = new UI::Text(UI::Core::font, {10,90}, {150,15}, "Paused", sf::Color::White);
    pausedText->setAutoFit(false);
    pausedText->setCharacterSize(17);
    pausedText->setParent(windowSquare);
  }
  UI::ToggleButton *pausedButton; {
    pausedButton = new UI::ToggleButton({10,90}, {20,20}, sf::Color::Green, sf::Color::Red);
    pausedButton->setParent(windowSquare);
    pausedButton->setAnchorPosition(UI::Allignment::TopRight);
    pausedButton->attachState(&paused);
    pausedButton->setPressEvent([&](UI::Button *b) -> bool {
      std::cout << "Paused Button Pressed\n";
      return true;
    });
    pausedButton->setReleaseEvent([](UI::Button *b) -> bool {
      std::cout << "Paused Button Released\n";
      return true;
    });

    UI::Core::buttons.push_back(pausedButton);
  }


  UI::ToggleButton *windowActiveButton; {
    windowActiveButton = new UI::ToggleButton({10,30}, {20,20}, sf::Color::Green, sf::Color::Red);
    windowActiveButton->setParent(&UI::Core::baseElement);
    windowActiveButton->setAnchorPosition(UI::Allignment::TopLeft);
    windowActiveButton->attachState(&windowSquare->active);
    windowActiveButton->setPressEvent([](UI::Button *b) -> bool {
      return true;
    });
    windowActiveButton->setReleaseEvent([](UI::Button *b) -> bool { return true; });

    UI::Core::buttons.push_back(windowActiveButton);
  }
}


int main(int argc, char *argv[]) {
  System::init();
  init_renderer();
  init_ui();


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

        shaders["Unlit"].use();
        shaders["Unlit"].setUniform("uProj", projMat);
        shaders["Unlit"].setUniform("uView", viewMat);
        
        shaders["Grass"].use();
        shaders["Grass"].setUniform("uProj", projMat);
        shaders["Grass"].setUniform("uView", viewMat);

        shaders["PostProcess"].use();
        shaders["PostProcess"].setUniform("uProj", projMat);
        shaders["PostProcess"].setUniform("uView", viewMat);

        shaders["Skybox"].use();
        shaders["Skybox"].setUniform("uProj", projMat);
        shaders["Skybox"].setUniform("uView", viewMat);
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
