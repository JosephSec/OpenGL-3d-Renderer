#pragma once

#include <cstdint>

#include <Renderer/API.hpp>

#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Transform.hpp>
#include <Renderer/Core/Texture.hpp>

#include <GL/glew.h>


namespace Renderer {
  // class RENDER3D_API RenderCommand {
  // public:
  //   void draw() const noexcept {
  //     if(mesh.get() == nullptr || shader.get() == nullptr) return;

  //     shader->use();
  //     shader->setUniform("uModel", transform.getModelMatrix());
  //     shader->setUniform("uInstanced", mesh->getIsInstanced());

  //     if(albedoTex.get() != nullptr) {
  //       shader->setUniform("uAlbedoTex", 11);
  //       albedoTex->bindUnit(11);
  //     }
  //     else shader->setUniform("uAlbedoTex", 10);

  //     if(normalTex.get() != nullptr) {
  //       shader->setUniform("uNormalTex", 12);
  //       normalTex->bindUnit(12);
  //     }
  //     else shader->setUniform("uNormalTex", 10);

  //     cullBackFace? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);

  //     mesh->use();
  //     mesh->draw(drawMode);
  //   }

  //   std::shared_ptr<Mesh>    mesh      = nullptr;
  //   std::shared_ptr<Shader>  shader    = nullptr;
  //   std::shared_ptr<Texture> albedoTex = nullptr;
  //   std::shared_ptr<Texture> normalTex = nullptr;
  //   Transform transform = Transform();
  //   GLenum drawMode = GL_TRIANGLES;
  //   bool cullBackFace = true;
  // };


  class RENDER3D_API MeshRenderer {
  public:
    enum class TextureType {
      Albedo = 0,
      Normal = 1,
      
      Count //leave last
    };
    static constexpr uint8_t MAX_TEXTURES = 12; //must match glsl shaders (TextureType::Count + 10)


    MeshRenderer(GLenum _drawMode = GL_TRIANGLES);
    ~MeshRenderer() = default;


    void draw() const noexcept;


    void setMesh(std::shared_ptr<Mesh> _mesh) noexcept {
      m_mesh = _mesh;
      if(m_mesh != nullptr) m_mesh->setInstances(m_transforms, GL_DYNAMIC_DRAW, false);
    }
    void setShader(std::shared_ptr<Shader> _shader) noexcept {
      m_shader = _shader;
    }

    std::shared_ptr<Mesh> getMesh() const noexcept {
      return m_mesh;
    }
    std::shared_ptr<Shader> getShader() const noexcept {
      return m_shader;
    }

    inline void setCullBackFace(bool _doCull) noexcept {
      m_cullBackFace = _doCull;
    }
    inline void setDrawMode(GLenum _mode) noexcept {
      m_drawMode = _mode;
    }

    inline bool isInstanced() const noexcept {
      return m_transforms.size() > 1;
    }
    

    ///@brief replaces all existing transform instances with _transform
    inline void setTransform(const Transform &_transform) noexcept {
      m_transforms = std::vector<Transform>{_transform};
      if(m_mesh != nullptr) m_mesh->setInstances(m_transforms, GL_DYNAMIC_DRAW, false);
    }
    ///@brief sets m_transforms = _transforms
    ///@warning if _transforms is empty; other transform related functiosn will break
    inline void setTransforms(const std::vector<Transform> &_transforms) noexcept {
      m_transforms = _transforms;
      if(m_mesh != nullptr) m_mesh->setInstances(m_transforms, GL_DYNAMIC_DRAW, false);
    }

    ///@returns m_transforms[0]
    inline Transform getTransform() const noexcept {
      return m_transforms[0];
    }
    ///@returns m_transforms
    inline std::vector<Transform> getTransforms() const noexcept {
      return m_transforms;
    }


    // Set a texture by semantic slot (albedo, normal, etc.)
    inline void setTexture(TextureType _type, std::shared_ptr<Texture> _texture) noexcept {
      m_textures[static_cast<int>(_type)] = _texture;
    }
    // Set a texture by raw index, offset past the named semantic slots
    inline void setTexture(int _index, std::shared_ptr<Texture> _texture) noexcept {
      m_textures[static_cast<int>(TextureType::Count) + _index] = _texture;
    }

    // Get a texture by semantic slot
    inline const std::shared_ptr<Texture> getTexture(TextureType _type) const noexcept {
      return m_textures[static_cast<int>(_type)];
    }
    // Get a texture by raw index, offset past the named semantic slots
    inline const std::shared_ptr<Texture> getTexture(int _index) const noexcept {
      return m_textures[static_cast<int>(TextureType::Count) + _index];
    }


  private:
    std::shared_ptr<Mesh> m_mesh = nullptr;
    std::shared_ptr<Shader> m_shader = nullptr;

    std::vector<Transform> m_transforms;
    std::vector<std::shared_ptr<Texture>> m_textures;

    bool m_cullBackFace = true;

    GLenum m_drawMode = GL_TRIANGLES;
  };
}
