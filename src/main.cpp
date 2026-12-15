#include <System.hpp>
#include <User.hpp>

#include <Renderer/Core.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Skybox.hpp>
#include <Renderer/Core/Camera.hpp>
#include <Renderer/Core/Light.hpp>
#include <Renderer/Core/MeshRenderer.hpp>
#include <Renderer/Passes/PostProcess.hpp>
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


static constexpr int SHADOW_RES = 400;
static GLuint fbo;
static std::shared_ptr<Renderer::Shader> shadowShader;
static std::vector<Renderer::Cubemap> shadowMap;
static void init_shadows() {
  glCreateFramebuffers(1, &fbo);

  glNamedFramebufferDrawBuffer(fbo, GL_NONE);
  glNamedFramebufferReadBuffer(fbo, GL_NONE);
}
static bool start_shadows() {
  if(fbo == 0) init_shadows();

  const int lightCount = Engine::Core::scene.lights.size();
  const int prevLightCount = shadowMap.size();

  shadowMap.reserve(lightCount);
  for(int i = prevLightCount; i < lightCount; i++) {
    shadowMap.emplace_back(SHADOW_RES, GL_DEPTH_COMPONENT24, 1);
    shadowMap.back()();
  }

  if(lightCount <= 0) {
    std::cout << "[SHADOW ERROR]: No lights to cast shadows with, skipping shadow pass\n";
    return false;
  }

  return true;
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
    Engine::Scene &scene = Engine::Core::scene;

    scene.init();

    scene.camera = std::make_shared<Renderer::Camera>();
    scene.camera->farPlane = 1000;
    scene.camera->fov = 90;

    scene.camera->transform.position = glm::vec3{4,4,4};
    scene.camera->transform.rotation = glm::quatLookAt(glm::normalize(-scene.camera->transform.position), glm::vec3{0,1,0});

    scene.skybox.loadFromFolder(System::PATH+"/assets/textures/skyboxs/OvercastSunset");


    scene.meshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube()));
    scene.meshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube({Renderer::Transform({}, glm::quat(), {1/8.0f, 5/8.0f, 1/8.0f})})));
    // scene.meshes.push_back(std::make_shared<Renderer::Mesh>(Renderer::MeshCreator::Cube()));
    // Renderer::MeshCreator::FlipMeshFaces(*scene.meshes.back());

    scene.loadShader("Unlit");
    scene.loadShader("Lit", true);

    scene.textures.insert({"Dirt-Block", std::make_shared<Renderer::Texture>(System::PATH+"/assets/textures/dirt_block.png")});
    scene.textures.insert({"Torch",      std::make_shared<Renderer::Texture>(System::PATH+"/assets/textures/torch.png")});


    Engine::GameObject dirtBlock;
    dirtBlock.setTransform(Renderer::Transform({-1,0,0}));
    dirtBlock.m_meshRenderer.setMesh(scene.meshes[0]);
    dirtBlock.m_meshRenderer.setShader(scene.GetShader("Lit"));
    dirtBlock.m_meshRenderer.setTexture(Renderer::MeshRenderer::TextureType::Albedo, Engine::Core::scene.textures["Dirt-Block"]);
    scene.gameObjects.push_back(dirtBlock);

    Engine::GameObject torch;
    torch.m_meshRenderer.setMesh(scene.meshes[1]);
    torch.m_meshRenderer.setShader(scene.GetShader("Unlit"));
    torch.m_meshRenderer.setTexture(Renderer::MeshRenderer::TextureType::Albedo, Engine::Core::scene.textures["Torch"]);
    torch.m_meshRenderer.getMesh()->editVertices([](auto _vertices) {
      const int vertexCount = _vertices.size();
      const int faceCount = vertexCount / 6;

      const float uvScale = 2 / 10.0f;

      for(int i = 0; i < 6; i++) {
        float &uvA = _vertices[2 * 6 + i].uv.y;
        if(uvA >= .999f) uvA = 1 - uvScale;
        else if(uvA <= .001f) uvA = 1;

        _vertices[3 * 6 + i].uv.y *= uvScale;
      }

      return _vertices;
    });
    scene.gameObjects.push_back(torch);


    { //Create Instances
      std::vector<Renderer::Transform> instances;
      const glm::ivec3 chunkSize = {10,10,10};
      instances.reserve(chunkSize.x * chunkSize.y * chunkSize.z);

      std::mt19937 gen(std::chrono::high_resolution_clock().now().time_since_epoch().count());
      std::uniform_int_distribution<int> rand(0,3);

      for(int x = 0; x < chunkSize.x; x++) {
        for(int y = 0; y < chunkSize.y; y++) {
          for(int z = 0; z < chunkSize.z; z++) {
            if(rand(gen) != 0) continue;

            instances.push_back(Renderer::Transform(glm::vec3{x,y,z} - glm::vec3(chunkSize) / 2.0f));
          }
        }
      }

      scene.gameObjects[0].m_meshRenderer.setTransforms(instances);
    } //Create Instances


    // Engine::GameObject testObj;
    // testObj.setTransform(Renderer::Transform({}, glm::quat(), glm::vec3(10)));
    // testObj.m_meshRenderer.setMesh(scene.meshes[2]);
    // testObj.m_meshRenderer.setShader(scene.GetShader("Lit"));
    // scene.gameObjects.push_back(testObj);


    scene.lights = {
      Renderer::Light{{0,0,0}, {1,0,0,1}, 10.0f},
      Renderer::Light{{0,0,0}, {1,1,0,1}, 10.0f},
      Renderer::Light{{0,0,0}, {1,0,1,1}, 10.0f},

      Renderer::Light{{0,0,0}, {0,1,0,1}, 10.0f},
      Renderer::Light{{0,0,0}, {0,1,1,1}, 10.0f},

      Renderer::Light{{0,0,0}, {0,0,1,1}, 10.0f},

      Renderer::Light{{0,0,0}, {1,1,1,1}, 10.0f},
    };
    for(Renderer::Light &light : scene.lights) {
      light.color.a = .75f;
    }
    scene.ambientLighting = {.1,.1,.1};
  } //Init Scene


  while(Renderer::Core::window->isOpen()) {
    while(const auto &eventOpt = Renderer::Core::window->pollEvent()) {
      const auto &event = *eventOpt;

      if(event.is<sf::Event::Closed>()) {
        Engine::Core::end();
        end_shadows();
      }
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
        static constexpr float lightRadius = 2;
        static constexpr float lightSpeed = .3f;

        const size_t lightCount = Engine::Core::scene.lights.size();
        std::vector<Renderer::Transform> instances(lightCount);

        for(size_t i = 0; i < lightCount; i++) {
          float phase = glm::two_pi<float>() * static_cast<float >(i) / (static_cast<float>(lightCount));
          float angle = t * lightSpeed + phase;

          Engine::Core::scene.lights[i].transform.position = glm::vec3{
             glm::cos(angle),
             glm::sin(angle + i),
            -glm::sin(angle)
          } * lightRadius;

          instances[i].position = Engine::Core::scene.lights[i].transform.position;
        }

        Engine::Core::scene.gameObjects[1].m_meshRenderer.setTransforms(instances);

        Engine::Core::scene.update();

        Engine::Core::scene.GetShader("Lit")->use();
        Engine::Core::scene.GetShader("Lit")->setUniform("uViewPos", Engine::Core::scene.camera->transform.position);
      } //Lighting
    } //Update
    { //Render
      Renderer::Core::clear();

      { //Scene
        Engine::Core::BeginWorldRender();

        if(start_shadows()) { //Shadow Pass
          glBindFramebuffer(GL_FRAMEBUFFER, fbo);

          std::shared_ptr<Renderer::Shader> shader = Engine::Core::scene.GetShader("Lit");

          glViewport(0,0, SHADOW_RES,SHADOW_RES);

          Renderer::Camera lightCamera;
          lightCamera.fov = 90;
          lightCamera.nearPlane = .1f;

          for(int i = 0; i < Engine::Core::scene.lights.size(); i++) {
            const Renderer::Light &light = Engine::Core::scene.lights[i];
            const glm::vec3 lightPos = light.transform.position;

            lightCamera.farPlane = light.radius;
            lightCamera.transform.position = lightPos;
            
            const glm::mat4x4 lightProj = lightCamera.getProjectionMatrix({SHADOW_RES,SHADOW_RES});
            const std::array<glm::mat4, 6> lightViews = {
              glm::lookAt(lightPos, lightPos+ glm::vec3{ 1.0f,  0.0f,  0.0f}, glm::vec3{0, -1.0f,  0.0f}), // 0: +X
              glm::lookAt(lightPos, lightPos+ glm::vec3{-1.0f,  0.0f,  0.0f}, glm::vec3{0, -1.0f,  0.0f}), // 1: -X
              glm::lookAt(lightPos, lightPos+ glm::vec3{ 0.0f,  1.0f,  0.0f}, glm::vec3{0,  0.0f,  1.0f}), // 2: +Y
              glm::lookAt(lightPos, lightPos+ glm::vec3{ 0.0f, -1.0f,  0.0f}, glm::vec3{0,  0.0f, -1.0f}), // 3: -Y
              glm::lookAt(lightPos, lightPos+ glm::vec3{ 0.0f,  0.0f,  1.0f}, glm::vec3{0, -1.0f,  0.0f}), // 4: +Z
              glm::lookAt(lightPos, lightPos+ glm::vec3{ 0.0f,  0.0f, -1.0f}, glm::vec3{0, -1.0f,  0.0f})  // 5: -Z
            };

            const GLuint shadowMapID = shadowMap[i].getID();

            shadowShader->use();
            shadowShader->setUniform("uLightPos", lightPos);
            shadowShader->setUniform("uLightRadius", light.radius);
            
            for(int face = 0; face < 6; face++) {
              glNamedFramebufferTextureLayer(fbo, GL_DEPTH_ATTACHMENT, shadowMapID, 0, face);

              const float clearDepth = 1;

              glClearNamedFramebufferfv(fbo, GL_DEPTH, 0, &clearDepth);

              const glm::mat4x4 lightSpace = lightProj * lightViews[face];
              shadowShader->setUniform("uLightSpace", lightSpace);
              
              for(const Engine::GameObject &gameObject : Engine::Core::scene.gameObjects) {
                shadowShader->setUniform("uModel", gameObject.m_transform.getModelMatrix());
                shadowShader->setUniform("uInstanced", gameObject.m_meshRenderer.isInstanced());

                gameObject.m_meshRenderer.getMesh()->use();
                gameObject.m_meshRenderer.getMesh()->draw();
              }
            }

            const int shadowMapUnit = 60 + i;
            shadowMap[i].bindUnit(shadowMapUnit);

            shader->use();
            shader->setUniform("uLights[" + std::to_string(i) + "].shadowMap", shadowMapUnit);
          }

          glViewport(0,0, Renderer::Core::windowSize.x,Renderer::Core::windowSize.y);
        } //Shadow Pass

        Renderer::PostProcess::start();
        if(Engine::Core::normalView == false && Engine::Core::uvView == false) {
          Engine::Core::scene.skybox.draw(Engine::Core::scene.camera.get());
        }

        Engine::Core::scene.draw();

        Renderer::PostProcess::finish(Engine::Core::scene.camera.get(), Engine::Core::sceneTime);

        if(Engine::Core::showGizmos) { //Draw Lights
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
