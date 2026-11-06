#pragma once
#include <Renderer/Utils/MeshCreator.hpp>
using namespace Renderer;


//before .inl
// static std::vector<Renderer::RenderCommand> renderCommands;
// static std::vector<Renderer::Mesh> meshes;
// static std::map<std::string, Renderer::Shader> shaders;
//before .inl


static void ReserveScene(size_t _n) {
  renderCommands.reserve(_n);
  meshes.reserve(_n);
}
static size_t AddObject(
  Renderer::Mesh _mesh,
  const Renderer::Transform &_t,
  const std::string &_shader,
  GLenum _drawMode = GL_TRIANGLES
) {
  meshes.push_back(std::move(_mesh));
  renderCommands.push_back({&meshes.back(), &shaders[_shader], _t, _drawMode});
  return renderCommands.size() - 1;
}
static void SetColor(const glm::vec4 _color) {
  MeshCreator::SetMeshColor(meshes.back(), _color);
}


static void LoadMeshShowcase() {
  ReserveScene(9);

  //Ground
  AddObject(MeshCreator::Quad(), Transform({0,-1,0}, glm::quat(), {20,1,20}), "Unlit", GL_TRIANGLES);
  SetColor({.05,.05,.05,1});
  //Ground
  
  //3D
  AddObject(MeshCreator::Cube(), Transform({-1.5f,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({1,0,0,1});
  
  AddObject(MeshCreator::Cylinder(), Transform({-1.5f,0,-1.5f}), "Unlit", GL_TRIANGLES);
  SetColor({0,1,0,1});
  //3D
  
  //2D
  AddObject(MeshCreator::Quad(), Transform({0,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({1,0,0,1});
  
  AddObject(MeshCreator::Circle(), Transform({0,0,-1.5f}), "Unlit", GL_TRIANGLES);
  SetColor({0,1,0,1});
  
  AddObject(MeshCreator::Triangle(), Transform({0,0,-3}), "Unlit", GL_TRIANGLES);
  SetColor({0,0,1,1});
  //2D
  
  //Gizmos
  AddObject(MeshCreator::WireCube(), Transform({1.5f,0,0}), "Unlit", GL_LINES);
  SetColor({1,0,0,1});

  AddObject(MeshCreator::WireCircle(), Transform({1.5f,0,-1.5f}), "Unlit", GL_LINES);
  SetColor({0,1,0,1});

  AddObject(MeshCreator::WireSphere(), Transform({1.5f,0,-3}), "Unlit", GL_LINES);
  SetColor({0,0,1,1});
  //Gizmos
}
#include <iostream>
static void UpdateMeshShowcase(float _dt) {
  static float _t = 0;
  _t += _dt;

  for(size_t i = 1; i < renderCommands.size(); i++) {
    renderCommands[i].transform.rotation = glm::angleAxis(glm::radians(90 * _t), glm::vec3{0,1,0});
  }
}