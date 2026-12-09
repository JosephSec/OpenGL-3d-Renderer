#pragma once

#include <Renderer/API.hpp>

#include <Renderer/Core/Mesh.hpp>
#include <Renderer/Core/Transform.hpp>

#include <GL/glew.h>


namespace Renderer {
  class RENDER3D_API MeshCreator {
  public:
    /// @brief params for mesh creation function
    /// @param _transform default Transform()
    /// @param _usage default GL_STATIC_DRAW
    /// @param _saveCPUSide default true
    struct CreateParams {
    public:
      CreateParams(const Transform &_transform = Transform(), GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSide = true)
      : transform(_transform), usage(_usage), saveCPUSide(_saveCPUSide) {}

      Transform transform = Transform();
      GLenum usage = GL_STATIC_DRAW;
      bool saveCPUSide = true;
    };


    static void SetMeshColor(Mesh &_mesh, const glm::vec4 _color);
    static void FlipMeshFaces(Mesh &_mesh);


    //3D
    static Mesh Cube(CreateParams _params = {});
    static Mesh Cylinder(float _radius = .5f, float _height = 1.0f, size_t _faces = 12ULL, CreateParams _params = {});
    static Mesh UVSphere(float _radius = .5f, size_t _stacks = 16ULL, size_t _sectors = 16ULL, CreateParams _params = {});
    //3D

    //2D
    static Mesh Quad(CreateParams _params = {});
    static Mesh Circle(float _radius = .5f, size_t _faces = 12ULL, CreateParams _params = {});
    static Mesh Triangle(CreateParams _params = {});
    //2D

    //Gizmos
    static Mesh WireCube(CreateParams _params = {});
    static Mesh WireCircle(float _radius = .5f, size_t _edges = 12ULL, CreateParams _params = {});
    static Mesh WireSphere(float _radius = .5f, size_t _edges = 12ULL, CreateParams _params = {});
    //Gizmos
  };
}