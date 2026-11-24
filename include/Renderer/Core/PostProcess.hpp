#pragma once

#include <Renderer/API.hpp>

#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Camera.hpp>

#include <GL/glew.h>


namespace Renderer {
  class RENDER3D_API PostProcess {
  private:
    static GLuint fbo;
    static GLuint vao;
    static Renderer::Texture colorTex;
    static Renderer::Texture depthTex;
    static Renderer::Texture normalTex;
    static glm::ivec2 postSize;

  public:
    static void init(const glm::ivec2 _size);
    static void end();

    static void start();
    static void finish(Renderer::Shader *_shader, Renderer::Camera *_camera, float _t);

    static void resize(const glm::ivec2 _size);
  };
}