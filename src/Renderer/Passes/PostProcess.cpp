#include <Renderer/Passes/PostProcess.hpp>
using namespace Renderer;

#include <Renderer/Core.hpp>

#include <iostream>


//private
GLuint PostProcess::s_fbo;
GLuint PostProcess::s_vao;

Renderer::Texture PostProcess::s_colorTex;
Renderer::Texture PostProcess::s_normalTex;
Renderer::Texture PostProcess::s_uvTex;
Renderer::Texture PostProcess::s_depthTex;

glm::ivec2 PostProcess::s_postSize;

bool PostProcess::s_isActive = true;
RenderMode PostProcess::s_renderMode = RenderMode::Default;
std::shared_ptr<Shader> PostProcess::s_shader;
//private


void PostProcess::init(const glm::ivec2 _size, const std::shared_ptr<Shader> _shader) {
  glCreateFramebuffers(1, &s_fbo);
  glCreateVertexArrays(1, &s_vao);

  resize(_size);

  s_shader = _shader;
}
void PostProcess::end() {
  GLuint buffers[2] = {s_fbo, s_vao};
  glDeleteFramebuffers(2, buffers);
}

void PostProcess::start() {
  glBindFramebuffer(GL_FRAMEBUFFER, s_fbo);
  glViewport(0,0, s_postSize.x,s_postSize.y);

  const float clearColor[4] = {0,0,0,1};
  const float clearNormal[4] = {0,0,0,0};
  const float clearUV[4] = {0,0,0,0};
  const float clearDepth = 1;

  glClearNamedFramebufferfv(s_fbo, GL_COLOR, 0, clearColor);
  glClearNamedFramebufferfv(s_fbo, GL_COLOR, 1, clearNormal);
  glClearNamedFramebufferfv(s_fbo, GL_COLOR, 2, clearUV);
  glClearNamedFramebufferfv(s_fbo, GL_DEPTH, 0, &clearDepth);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void PostProcess::finish(Renderer::Camera *_camera, float _t) {
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0,0, Renderer::Core::windowSize.x, Renderer::Core::windowSize.y);
  glDisable(GL_DEPTH_TEST);

  s_colorTex.bindUnit(1);
  s_normalTex.bindUnit(2);
  s_uvTex.bindUnit(3);
  s_depthTex.bindUnit(4);

  s_shader->use();
  s_shader->setUniform("uColor", 1);
  s_shader->setUniform("uNormal", 2);
  s_shader->setUniform("uUV", 3);
  s_shader->setUniform("uDepth", 4);
  s_shader->setUniform("uViewSize", glm::vec2{Renderer::Core::windowSize});
  s_shader->setUniform("uCameraWorldPos", _camera->transform.position);
  s_shader->setUniform("uTime", _t);

  glBindVertexArray(s_vao);
  glDrawArrays(GL_TRIANGLES, 0, 3);

  glEnable(GL_DEPTH_TEST);
}

void PostProcess::resize(const glm::ivec2 _size) {
  s_postSize = _size;

  s_colorTex  = Renderer::Texture(s_postSize, GL_RGBA8, 1);
  s_normalTex = Renderer::Texture(s_postSize, GL_RGBA16F, 1);
  s_uvTex     = Renderer::Texture(s_postSize, GL_RGBA16F, 1);
  s_depthTex  = Renderer::Texture(s_postSize, GL_DEPTH_COMPONENT24, 1);

  glNamedFramebufferTexture(s_fbo, GL_COLOR_ATTACHMENT0, s_colorTex.getID(),  0);
  glNamedFramebufferTexture(s_fbo, GL_COLOR_ATTACHMENT1, s_normalTex.getID(), 0);
  glNamedFramebufferTexture(s_fbo, GL_COLOR_ATTACHMENT2, s_uvTex.getID(),     0);
  glNamedFramebufferTexture(s_fbo, GL_DEPTH_ATTACHMENT,  s_depthTex.getID(),  0);

  GLenum attachments[3] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
  glNamedFramebufferDrawBuffers(s_fbo, 3, attachments);

  if(glCheckNamedFramebufferStatus(s_fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    std::cout << "[POST PROCESS ERROR]: Post process framebuffer is incomplete\n";
  }
}
