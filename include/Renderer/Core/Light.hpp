#pragma once

#include <Renderer/API.hpp>

#include <Renderer/Core/Transform.hpp>


namespace Renderer {
  class RENDER3D_API Light {
  public:
    Light(const glm::vec3 _pos = glm::vec3(0), const glm::vec4 _color = glm::vec4(1), float _radius = 5)
    : transform(_pos, glm::quat(), glm::vec3(1)), color(_color), radius(_radius) {}

    Transform transform;
    glm::vec4 color = glm::vec4(1);
    float radius = 5;
  };
}