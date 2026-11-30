#include <Renderer/Core/PostProcess.hpp>
using namespace Renderer;

#include <Renderer/Core.hpp>

#include <iostream>



GLuint PostProcess::fbo;
GLuint PostProcess::vao;
Renderer::Texture PostProcess::colorTex;
Renderer::Texture PostProcess::normalTex;
Renderer::Texture PostProcess::uvTex;
Renderer::Texture PostProcess::depthTex;
glm::ivec2 PostProcess::postSize;


void PostProcess::init(const glm::ivec2 _size) {
  glCreateFramebuffers(1, &fbo);
  glCreateVertexArrays(1, &vao);

  resize(_size);
}
void PostProcess::end() {
  GLuint buffers[2] = {fbo, vao};
  glDeleteFramebuffers(2, buffers);
}

void PostProcess::start() {
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glViewport(0,0, postSize.x,postSize.y);

  const float clearColor[4] = {0,0,0,1};
  const float clearNormal[4] = {0,0,0,0};
  const float clearUV[4] = {0,0,0,0};
  const float clearDepth = 1;

  glClearNamedFramebufferfv(fbo, GL_COLOR, 0, clearColor);
  glClearNamedFramebufferfv(fbo, GL_COLOR, 1, clearNormal);
  glClearNamedFramebufferfv(fbo, GL_COLOR, 2, clearUV);
  glClearNamedFramebufferfv(fbo, GL_DEPTH, 0, &clearDepth);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void PostProcess::finish(Renderer::Shader *_shader, Renderer::Camera *_camera, float _t) {
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0,0, Renderer::Core::windowSize.x, Renderer::Core::windowSize.y);
  glDisable(GL_DEPTH_TEST);

  colorTex.bindUnit(1);
  normalTex.bindUnit(2);
  uvTex.bindUnit(3);
  depthTex.bindUnit(4);

  _shader->use();
  _shader->setUniform("uColor", 1);
  _shader->setUniform("uNormal", 2);
  _shader->setUniform("uUV", 3);
  _shader->setUniform("uDepth", 4);
  _shader->setUniform("uViewSize", glm::vec2{Renderer::Core::windowSize});
  _shader->setUniform("uCameraWorldPos", _camera->transform.position);
  _shader->setUniform("uTime", _t);

  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 3);

  glEnable(GL_DEPTH_TEST);
}

void PostProcess::resize(const glm::ivec2 _size) {
  postSize = _size;

  colorTex  = Renderer::Texture(postSize, GL_RGBA8, 1);
  normalTex = Renderer::Texture(postSize, GL_RGBA16F, 1);
  uvTex     = Renderer::Texture(postSize, GL_RGBA16F, 1);
  depthTex  = Renderer::Texture(postSize, GL_DEPTH_COMPONENT24, 1);

  glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT0, colorTex.getID(),  0);
  glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT1, normalTex.getID(), 0);
  glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT2, uvTex.getID(),     0);
  glNamedFramebufferTexture(fbo, GL_DEPTH_ATTACHMENT,  depthTex.getID(),  0);

  GLenum attachments[3] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
  glNamedFramebufferDrawBuffers(fbo, 3, attachments);

  if(glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    std::cout << "[POST PROCESS ERROR]: Post process framebuffer is incomplete\n";
  }
}
