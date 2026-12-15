#pragma once

#include <Renderer/API.hpp>

#include <Renderer/Core/Shader.hpp>
#include <Renderer/Core/Texture.hpp>
#include <Renderer/Core/Camera.hpp>

#include <GL/glew.h>


namespace Renderer {
  enum class RenderMode {
    Default = 0,
    Normal = 1,
    UV = 2,
    Depth = 3
  };

  class RENDER3D_API PostProcess {
  private:
    static GLuint s_fbo;
    static GLuint s_vao;

    static Renderer::Texture s_colorTex;
    static Renderer::Texture s_normalTex;
    static Renderer::Texture s_uvTex;
    static Renderer::Texture s_depthTex;

    static glm::ivec2 s_postSize;

    static bool s_isActive;
    static RenderMode s_renderMode;
    static std::shared_ptr<Shader> s_shader;


  public:
    static void init(const glm::ivec2 _size, const std::shared_ptr<Shader> _shader);
    static void end();


    static void start();
    static void finish(Renderer::Camera *_camera, float _t);


    static void resize(const glm::ivec2 _size);

    static void SetRenderMode(RenderMode _mode) {
      s_renderMode = _mode;
      s_shader->use();
      s_shader->setUniform("uRenderMode", static_cast<int>(s_renderMode));
    }
    static void SetActive(bool _active) {
      s_isActive = _active;
      s_shader->use();
      s_shader->setUniform("uDoPost", s_isActive); 
    }
  };
}