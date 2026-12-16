#include <Engine/Core/Scene.hpp>
using namespace Engine;

#include <Renderer/Core.hpp>


void GameObject::draw() const {
  if(m_meshRenderer.getMesh() == nullptr || m_meshRenderer.getShader() == nullptr) return;

  // m_meshRenderer.setTransform(transform);
  m_meshRenderer.draw();
}



void Scene::init() {
  skybox();
}
void Scene::update() {
  if(camera.get() != nullptr) {
    const glm::mat4 projMat = camera->getProjectionMatrix(Renderer::Core::windowSize);
    const glm::mat4 viewMat = camera->getViewMatrix();

    for(const auto &[name, shader] : m_shaders) {
      shader->use();
      shader->setUniform("uProj", projMat);
      shader->setUniform("uView", viewMat);
    }
  }

  for(const auto &shader : m_lighting_shaders) {
    shader->use();

    shader->setUniform("uViewPos", camera->transform.position);
    shader->setUniform("uAmbientLighting", ambientLighting);

    for(int i = 0; i < lights.size(); i++) {
      const std::string prefix = "uLights[" + std::to_string(i) + "].";
      shader->setUniform(prefix + "position", lights[i].transform.position);
      shader->setUniform(prefix + "color", lights[i].color);
      shader->setUniform(prefix + "radius", lights[i].radius);
      // lights[i].useShadow(shader, i);
    }
  }
}
void Scene::draw() const {
  for(const GameObject &obj : gameObjects) obj.draw();
}


void Scene::loadShader(const std::string &_name, bool _hasLighting) noexcept {
  m_shaders[_name] = std::make_shared<Renderer::Shader>(_name);
  if(_hasLighting) m_lighting_shaders.push_back(m_shaders[_name]);
}
std::shared_ptr<Renderer::Shader> Scene::GetShader(const std::string &_name) noexcept {
  return m_shaders[_name];
}
