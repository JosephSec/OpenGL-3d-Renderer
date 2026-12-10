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

#include <Engine/Core.hpp>
#include <Engine/Core/Scene.hpp>

#include <random>
#include <chrono>
#include <map>

#include <iostream>


static GLuint fbo;
static Renderer::Texture shadowDepthTex;
static std::shared_ptr<Renderer::Shader> shadowShader;
static void start_shadows() {
  shadowDepthTex = Renderer::Texture(Renderer::Core::windowSize, GL_DEPTH_COMPONENT24, 1);

  glCreateFramebuffers(1, &fbo);
  glNamedFramebufferTexture(fbo, GL_DEPTH_ATTACHMENT, shadowDepthTex.getID(), 0);

  glNamedFramebufferDrawBuffer(fbo, GL_NONE);
  glNamedFramebufferReadBuffer(fbo, GL_NONE);

  if(glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    std::cout << "[SHADOW ERROR]: Shadow pass framebuffer is incomplete\n";
  }

  const float clearDepth = 1;

  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glClearNamedFramebufferfv(fbo, GL_DEPTH, 0, &clearDepth);

  shadowShader->use();
}
static void end_shadows() {
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glDeleteFramebuffers(1, &fbo);
}


static void init_renderer() {
  Renderer::Core::init(true);
  Renderer::Core::initPost("PostProcess");
  Renderer::Core::initSkybox("Skybox");

  Renderer::Core::window->setActive(true);
}
int main(int argc, char *argv[]) {
  System::init();
  init_renderer();
  Engine::Core::init();

  shadowShader = std::make_shared<Renderer::Shader>("Shadow");


  { //Init Scene
    Engine::Core::scene.init();

    Engine::Core::scene.camera = std::make_shared<Renderer::Camera>();
    Engine::Core::scene.camera->farPlane = 1000;
    Engine::Core::scene.camera->fov = 90;

    Engine::Core::scene.skybox.loadFromFolder(System::PATH+"/assets/textures/skyboxs/OvercastSunset");


    Engine::Core::scene.meshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube()));
    Engine::Core::scene.meshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube()));
    Renderer::MeshCreator::FlipMeshFaces(*Engine::Core::scene.meshes.back());

    Engine::Core::scene.loadShader("Unlit");
    Engine::Core::scene.loadShader("Lit", true);

    Engine::Core::scene.textures.insert({"Dirt-Block", std::make_shared<Renderer::Texture>(System::PATH+"/assets/textures/dirt_block.png")});


    Engine::Core::scene.gameObjects.push_back(Engine::GameObject());
    Engine::Core::scene.gameObjects.back().m_meshRenderer.setMesh(Engine::Core::scene.meshes[0]);
    Engine::Core::scene.gameObjects.back().m_meshRenderer.setShader(Engine::Core::scene.GetShader("Lit"));
    Engine::Core::scene.gameObjects.back().m_meshRenderer.setTexture(Renderer::MeshRenderer::TextureType::Albedo, Engine::Core::scene.textures["Dirt-Block"]);

    Engine::GameObject testObj;
    testObj.transform.scale = glm::vec3(10);
    testObj.m_meshRenderer.setMesh(Engine::Core::scene.meshes[1]);
    testObj.m_meshRenderer.setShader(Engine::Core::scene.GetShader("Lit"));
    Engine::Core::scene.gameObjects.push_back(testObj);

    Engine::Core::scene.lights = {
      // Renderer::Light{{0,0,0}, {1,0,0,1}, 7.5f},
      // Renderer::Light{{0,0,0}, {0,1,0,1}, 7.5f},
      // Renderer::Light{{0,0,0}, {0,0,1,1}, 7.5f},
      Renderer::Light{{0,0,0}, {1,1,1,1}, 7.5f},
    };
    Engine::Core::scene.ambientLighting = {.1,.1,.1};
  } //Init Scene


  while(Renderer::Core::window->isOpen()) {
    while(const auto &eventOpt = Renderer::Core::window->pollEvent()) {
      const auto &event = *eventOpt;

      if(event.is<sf::Event::Closed>()) Engine::Core::end();
      else if(const auto *resized = event.getIf<sf::Event::Resized>()) Renderer::Core::UpdateWindowSize();
      else if(event.is<sf::Event::FocusLost>()) User::HandleFocusLost();

      else if(const auto *keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        User::HandleKeyPressed(keyPressed);
        if(keyPressed->code == sf::Keyboard::Key::F1) Engine::Core::ToggleWireframeMode();
        else if(keyPressed->code == sf::Keyboard::Key::F2) Engine::Core::doPost = !Engine::Core::doPost;
        else if(keyPressed->code == sf::Keyboard::Key::F3) Engine::Core::paused = !Engine::Core::paused;

        else if(keyPressed->code == sf::Keyboard::Key::F11) Renderer::Core::ToggleBorderlessFullscreen();
      }
      else if(const auto *mouseButtonPressed = event.getIf<sf::Event::MouseButtonPressed>()) User::HandleMouseButtonPressed(mouseButtonPressed);
      else if(const auto *mouseButtonReleased = event.getIf<sf::Event::MouseButtonReleased>()) User::HandleMouseButtonReleased(mouseButtonReleased);
      else if(const auto *mouseWheelScroll = event.getIf<sf::Event::MouseWheelScrolled>()) {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
          Engine::Core::speed += mouseWheelScroll->delta;
          Engine::Core::speed = std::clamp(Engine::Core::speed, 0, 200);
        }
      }
    }

    static float t = 0;
    if(Engine::Core::paused == false) t += System::deltaTime;

    { //Update
      System::update();
      User::update();
      Engine::Core::update(System::deltaTime);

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

          Engine::Core::scene.camera->transform.position += (Engine::Core::scene.camera->transform.rotation * glm::normalize(moveDir)) * speed;
        }

        if(glm::length(glm::vec2(User::Cursor::delta)) != 0) {
          const glm::vec2 lookDelta = -glm::vec2(User::Cursor::delta) * System::deltaTime;

          const glm::quat pitch = glm::angleAxis(lookDelta.y, glm::vec3(1,0,0));
          const glm::quat yaw = glm::angleAxis(lookDelta.x, glm::vec3(0,1,0));
          Engine::Core::scene.camera->transform.rotation = glm::normalize(yaw * Engine::Core::scene.camera->transform.rotation * pitch);
        }
      } //Camera Control

      { //Lighting
        Engine::Core::scene.update();
        
        static constexpr float lightRadius = 3;
        static constexpr float lightSpeed = 1;
        for(int i = 0; i < Engine::Core::scene.lights.size(); i++) {
          float lightT = t + glm::two_pi<float>() * i / 4.0f;

          Engine::Core::scene.lights[i].transform.position = glm::vec3{
             glm::cos(lightT * lightSpeed),
             glm::sin(lightT * lightSpeed + i),
            -glm::sin(lightT * lightSpeed)
          } * lightRadius;
        }
      } //Lighting
    } //Update
    { //Render
      Renderer::Core::clear();

      { //Scene
        Engine::Core::BeginWorldRender();

        { //Shadow Pass
          start_shadows();
          const Renderer::Light &light = Engine::Core::scene.lights[0];
          const glm::mat4x4 lightProj = Engine::Core::scene.camera->getProjectionMatrix(Renderer::Core::windowSize);
          const glm::mat4x4 lightView = glm::lookAt(light.transform.position, glm::vec3(0), {0,1,0});
          const glm::mat4x4 lightSpace = lightProj * lightView;

          shadowShader->setUniform("uLightSpace", lightSpace);
          for(const Engine::GameObject &gameObject : Engine::Core::scene.gameObjects) {
            shadowShader->setUniform("uModel", gameObject.transform.getModelMatrix());

            gameObject.m_meshRenderer.getMesh()->use();
            gameObject.m_meshRenderer.getMesh()->draw();
          }

          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            const sf::Vector2u texSize = {
              static_cast<unsigned int>(shadowDepthTex.getSize().x),
              static_cast<unsigned int>(shadowDepthTex.getSize().y)
            };

            std::vector<float> depth(texSize.x * texSize.y);
            shadowDepthTex.readImage(depth.data(), GL_DEPTH_COMPONENT, GL_FLOAT, static_cast<GLsizei>(depth.size() * sizeof(float)), 0);
            
            std::vector<uint8_t> pixels(depth.size() * 4);
            for(int i = 0; i < depth.size(); i++) {
              uint8_t v = static_cast<uint8_t>(depth[i] * 255.0f);
              pixels[i * 4 + 0] = v;
              pixels[i * 4 + 1] = v;
              pixels[i * 4 + 2] = v;
              pixels[i * 4 + 3] = 255;
            }

            sf::Image image(texSize, pixels.data());
            image.flipVertically();
            bool x = image.saveToFile(System::PATH+"/assets/shadow_test.png");
          }

          end_shadows();
          

          Engine::Core::scene.GetShader("Unlit")->use();
          Engine::Core::scene.GetShader("Unlit")->setUniform("uLightSpace", lightSpace);
          Engine::Core::scene.GetShader("Unlit")->setUniform("uShadowTex", 5);
          
          Engine::Core::scene.GetShader("Lit")->use();
          Engine::Core::scene.GetShader("Lit")->setUniform("uLightSpace", lightSpace);
          Engine::Core::scene.GetShader("Lit")->setUniform("uShadowTex", 5);
          
          shadowDepthTex.bindUnit(5);
        } //Shadow Pass

        Renderer::PostProcess::start();
        if(Engine::Core::normalView == false && Engine::Core::uvView == false) {
          Engine::Core::scene.skybox.draw(Engine::Core::scene.camera.get());
        }

        Engine::Core::scene.draw();

        Renderer::PostProcess::finish(Engine::Core::scene.camera.get(), Engine::Core::sceneTime);

        { //Draw Lights
          GLint polygonMode[2];
          glGetIntegerv(GL_POLYGON_MODE, polygonMode);
          glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

          glDisable(GL_DEPTH_TEST);
          std::shared_ptr<Renderer::Mesh> lightMesh = std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::UVSphere(.1f, 8,8));

          Renderer::MeshRenderer lightRenderer;
          lightRenderer.setMesh(lightMesh);
          lightRenderer.setShader(Engine::Core::scene.GetShader("Unlit"));

          for(const Renderer::Light &light : Engine::Core::scene.lights) {
            Renderer::MeshCreator::SetMeshColor(*lightMesh.get(), light.color);
            lightRenderer.setTransform(light.transform);
            lightRenderer.draw();
          }

          glPolygonMode(GL_FRONT_AND_BACK, polygonMode[1]);
        } //Draw Lights
      } //Scene
      { //UI
        Engine::Core::BeginUIRender();

        UI::Core::draw();
        Engine::Core::DrawUI();

        Renderer::Core::window->popGLStates();
      } //UI

      Renderer::Core::display();
    } //Render
  }

  return 0;
}
