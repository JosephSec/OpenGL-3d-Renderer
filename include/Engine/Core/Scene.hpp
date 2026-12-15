#pragma once

#include <map>

#include <Renderer/Core/Transform.hpp>
#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/MeshRenderer.hpp>
#include <Renderer/Core/Skybox.hpp>
#include <Renderer/Core/Light.hpp>


namespace Engine {  
  class GameObject {
  public:
    void draw() const;
    void setTransform(const Renderer::Transform &_transform) {
      m_transform = _transform;
      m_meshRenderer.setTransform(_transform);
    }
  
  // private:
    Renderer::Transform m_transform;
    mutable Renderer::MeshRenderer m_meshRenderer;
  };

  class Scene {
  public:
    void init();
    void update();
    void draw() const;


    void loadShader(const std::string &_name, bool _hasLighting = false) noexcept;
    std::shared_ptr<Renderer::Shader> GetShader(const std::string &_name) noexcept;


    std::vector<std::shared_ptr<Renderer::Mesh>> meshes;
    std::map<std::string, std::shared_ptr<Renderer::Texture>> textures;

    std::vector<Renderer::Light> lights;
    glm::vec3 ambientLighting;

    std::shared_ptr<Renderer::Camera> camera;
    Renderer::Skybox skybox;

    std::vector<GameObject> gameObjects;

  private:
    std::map<std::string, std::shared_ptr<Renderer::Shader>> m_shaders;
    std::vector<std::shared_ptr<Renderer::Shader>> m_lighting_shaders;
  };
}