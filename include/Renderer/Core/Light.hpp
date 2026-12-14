#pragma once

#include <Renderer/API.hpp>

#include <Renderer/Core/Transform.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Shader.hpp>

#include <GL/glew.h>


namespace Renderer {
  static constexpr int SHADOW_RESOLUTION = 1024;

  class RENDER3D_API Light {
  public:
    Light(const glm::vec3 _pos = glm::vec3(0), const glm::vec4 _color = glm::vec4(1), float _radius = 5)
    : transform(_pos, glm::quat(), glm::vec3(1)),
      color(_color), radius(_radius) {}
      // m_shadowMap(glm::ivec2(SHADOW_RESOLUTION), GL_DEPTH_COMPONENT24, 1) {}

    Transform transform;
    glm::vec4 color = glm::vec4(1);
    float radius = 5;

  //   void startShadows(GLuint _fbo) const {
  //     glNamedFramebufferTexture(_fbo, GL_DEPTH_ATTACHMENT, m_shadowMap.getID(), 0);
  //   }
  //   void bindShadows(std::shared_ptr<Shader> _shader, int _lightIndex) const {
  //     const int shadowMapUnit = 60 + _lightIndex;

  //     _shader->use();
  //     _shader->setUniform("uLights[" + std::to_string(_lightIndex) + "].shadowMap", shadowMapUnit);
  //     m_shadowMap.bindUnit(shadowMapUnit);
  //   }

  // private:
  //   Texture m_shadowMap;
  };
}