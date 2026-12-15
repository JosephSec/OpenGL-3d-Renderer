#include <Renderer/Utils/MeshCreator.hpp>
using namespace Renderer;

#include <iostream>


void MeshCreator::SetMeshColor(Mesh &_mesh, const glm::vec4 _color) {
  _mesh.editVertices([&_color](std::vector<Mesh::Vertex> _vertices) {
    for(Mesh::Vertex &vertex : _vertices) {
      vertex.color = _color;
    }
    return _vertices;
  });
}
void MeshCreator::FlipMeshFaces(Mesh &_mesh) {
  _mesh.editIndices([](std::vector<Mesh::Index> _indices) {
    const unsigned int faceCount = _indices.size() / 3;
    if(faceCount < 1) {
      std::cout << "[MESH CREATOR WARNING]: Not enough indices to flip faces\n";
      return _indices;
    }

    for(int i = 0; i < faceCount; i++) {
      std::swap(_indices[i * 3], _indices[i * 3 + 1]);
    }
    return _indices;
  });
  _mesh.editVertices([](std::vector<Mesh::Vertex> _vertices) {
    for(Mesh::Vertex &vertex : _vertices) vertex.normal = -vertex.normal;
    return _vertices;
  });
}


//3D
Mesh MeshCreator::Cube(CreateParams _params) {
  Mesh cube;
  cube();

  std::vector<glm::vec3> verts = {
    Transform::Apply({-.5f,-.5f, .5f}, _params.transform),
    Transform::Apply({-.5f, .5f, .5f}, _params.transform),
    Transform::Apply({ .5f, .5f, .5f}, _params.transform),
    Transform::Apply({ .5f,-.5f, .5f}, _params.transform),

    Transform::Apply({-.5f,-.5f,-.5f}, _params.transform),
    Transform::Apply({-.5f, .5f,-.5f}, _params.transform),
    Transform::Apply({ .5f, .5f,-.5f}, _params.transform),
    Transform::Apply({ .5f,-.5f,-.5f}, _params.transform),
  };
  std::vector<Mesh::Index> indices = {
    0,1,2, 0,2,3, //+z
    7,6,5, 7,5,4, //-z

    0,3,7, 0,7,4, //-y
    1,5,6, 1,6,2, //+y

    4,5,1, 4,1,0, //-x
    3,2,6, 3,6,7, //+x
  };
  std::vector<glm::vec2> uvs = {
    {0,1}, {0,0}, {1,0}, {1,1}
  };
  std::vector<Mesh::Index> uvIndices = {
    0,1,2, 0,2,3, //+z
    0,1,2, 0,2,3, //-z

    0,1,2,0,2,3, //-y
    0,1,2,0,2,3, //+y

    0,1,2,0,2,3, //-x
    0,1,2,0,2,3, //+x
  };

  std::vector<Mesh::Vertex> newVerts;
  const std::vector<glm::vec3> faceNormals = {
    { 0, 0, 1}, { 0, 0,-1},
    { 0,-1, 0}, { 0, 1, 0},
    {-1, 0, 0}, { 1, 0, 0}
  };
  for(int i = 0; i < indices.size(); i++) {
    newVerts.push_back(Mesh::Vertex{verts[indices[i]], {1,1,1,1}, uvs[uvIndices[i]], faceNormals[i / 6]});
  }

  for(int i = 0; i < indices.size(); i++) indices[i] = i;


  cube.setVertices(newVerts, _params.usage, _params.saveCPUSide);
  cube.setIndices(indices, _params.usage, _params.saveCPUSide);

  return cube;
}
Mesh MeshCreator::Cylinder(float _radius, float _height, size_t _faces, CreateParams _params) {
  Mesh cylinder;
  cylinder();

  if(_faces == 0) return cylinder;

  // The side, bottom cap, and top cap each need their own normals, so they
  // cannot share vertices.  We build three separate vertex runs and append
  // their indices with the appropriate offsets.
  //
  //  Side    : vertices 0 .. 2*(faces+1)-1   (bottom/top pairs, one extra to
  //            close the seam with a clean UV=1 column)
  //  Bottom  : vertices sideCnt .. sideCnt+faces
  //  Top     : vertices sideCnt+faces+1 .. end
  //
  // Normals
  //   Side   : outward radial  (cos, 0, sin)
  //   Bottom : straight down   (0, -1, 0)
  //   Top    : straight up     (0,  1, 0)
  //
  // UVs
  //   Side   : u = angle/2pi, v = 0 (bottom) / 1 (top)   → cylindrical unwrap
  //   Caps   : u = 0.5+cos*0.5, v = 0.5+sin*0.5          → disc unwrap

  const size_t seams    = _faces + 1; // one extra column so u goes 0→1 cleanly
  const float  halfH    = _height * 0.5f;
  const float  twoPi    = glm::two_pi<float>();

  std::vector<Mesh::Vertex> vertices;
  std::vector<Mesh::Index>  indices;

  // ---- side ----
  // bottom ring first (even), top ring (odd), then duplicate the first column
  // at u=1 to close the seam without a discontinuous UV jump.
  for(size_t i = 0; i <= _faces; i++) {
    float u     = static_cast<float>(i) / static_cast<float>(_faces);
    float angle = twoPi * u;
    float c     = glm::cos(angle);
    float s     = glm::sin(angle);
    glm::vec3 n = {c, 0.0f, s};

    // bottom vertex (v=0)
    vertices.push_back(Mesh::Vertex{
      {c * _radius, -halfH, s * _radius},
      {1,1,1,1},
      {u, 0.0f},
      n
    });
    // top vertex (v=1)
    vertices.push_back(Mesh::Vertex{
      {c * _radius,  halfH, s * _radius},
      {1,1,1,1},
      {u, 1.0f},
      n
    });
  }

  // side triangles: each quad = bottom-left, bottom-right, top-left  +  top-left, bottom-right, top-right
  for(size_t i = 0; i < _faces; i++) {
    Mesh::Index bl = static_cast<Mesh::Index>(2 * i);
    Mesh::Index tl = bl + 1;
    Mesh::Index br = bl + 2;
    Mesh::Index tr = bl + 3;
    indices.insert(indices.end(), {bl, br, tl});
    indices.insert(indices.end(), {tl, br, tr});
  }

  // ---- bottom cap ----
  const Mesh::Index bottomOffset = static_cast<Mesh::Index>(vertices.size());
  for(size_t i = 0; i < _faces; i++) {
    float u     = static_cast<float>(i) / static_cast<float>(_faces);
    float angle = twoPi * u;
    float c     = glm::cos(angle);
    float s     = glm::sin(angle);
    vertices.push_back(Mesh::Vertex{
      {c * _radius, -halfH, s * _radius},
      {1,1,1,1},
      {0.5f + c * 0.5f, 0.5f + s * 0.5f},
      {0.0f, -1.0f, 0.0f}
    });
  }
  // bottom cap center
  const Mesh::Index bottomCenter = static_cast<Mesh::Index>(vertices.size());
  vertices.push_back(Mesh::Vertex{{0.0f, -halfH, 0.0f}, {1,1,1,1}, {0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}});

  for(size_t i = 0; i < _faces; i++) {
    Mesh::Index cur  = bottomOffset + static_cast<Mesh::Index>(i);
    Mesh::Index next = bottomOffset + static_cast<Mesh::Index>((i + 1) % _faces);
    // CCW from below (normal pointing down = -Y)
    indices.insert(indices.end(), {bottomCenter, next, cur});
  }

  // ---- top cap ----
  const Mesh::Index topOffset = static_cast<Mesh::Index>(vertices.size());
  for(size_t i = 0; i < _faces; i++) {
    float u     = static_cast<float>(i) / static_cast<float>(_faces);
    float angle = twoPi * u;
    float c     = glm::cos(angle);
    float s     = glm::sin(angle);
    vertices.push_back(Mesh::Vertex{
      {c * _radius,  halfH, s * _radius},
      {1,1,1,1},
      {0.5f + c * 0.5f, 0.5f + s * 0.5f},
      {0.0f, 1.0f, 0.0f}
    });
  }
  // top cap center
  const Mesh::Index topCenter = static_cast<Mesh::Index>(vertices.size());
  vertices.push_back(Mesh::Vertex{{0.0f, halfH, 0.0f}, {1,1,1,1}, {0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}});

  for(size_t i = 0; i < _faces; i++) {
    Mesh::Index cur  = topOffset + static_cast<Mesh::Index>(i);
    Mesh::Index next = topOffset + static_cast<Mesh::Index>((i + 1) % _faces);
    // CCW from above (normal pointing up = +Y)
    indices.insert(indices.end(), {topCenter, cur, next});
  }

  cylinder.setVertices(vertices, _params.usage, _params.saveCPUSide);
  cylinder.setIndices(indices,   _params.usage, _params.saveCPUSide);

  return cylinder;
}
Mesh MeshCreator::UVSphere(float _radius, size_t _stacks, size_t _sectors, CreateParams _params) {
  Mesh sphere;
  sphere();

  if (_stacks == 0 || _sectors == 0) return sphere;

  { // vertices
    std::vector<Mesh::Vertex> vertices;
    vertices.reserve((_stacks + 1) * (_sectors + 1));

    for (size_t i = 0; i <= _stacks; i++) {
      float theta    = glm::pi<float>() * static_cast<float>(i) / static_cast<float>(_stacks);
      float sinTheta = glm::sin(theta);
      float cosTheta = glm::cos(theta);
      float v        = static_cast<float>(i) / static_cast<float>(_stacks);

      for (size_t j = 0; j <= _sectors; j++) {
        float phi = glm::two_pi<float>() * static_cast<float>(j) / static_cast<float>(_sectors);
        float u   = static_cast<float>(j) / static_cast<float>(_sectors);

        // Normal = outward unit vector; position = normal * radius
        glm::vec3 n = {sinTheta * glm::cos(phi), cosTheta, sinTheta * glm::sin(phi)};

        vertices.push_back(Mesh::Vertex{n * _radius, {1, 1, 1, 1}, {u, v}, n});
      }
    }

    sphere.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } // vertices

  { // indices
    // Winding matches existing GL_CW front-face convention used by the renderer.
    // Derives from the same axis direction as Cylinder's side triangles.
    std::vector<Mesh::Index> indices;
    indices.reserve(_stacks * _sectors * 6);

    for (size_t i = 0; i < _stacks; i++) {
      for (size_t j = 0; j < _sectors; j++) {
        Mesh::Index v0 = static_cast<Mesh::Index>( i      * (_sectors + 1) + j    );
        Mesh::Index v1 = static_cast<Mesh::Index>( i      * (_sectors + 1) + j + 1);
        Mesh::Index v2 = static_cast<Mesh::Index>((i + 1) * (_sectors + 1) + j    );
        Mesh::Index v3 = static_cast<Mesh::Index>((i + 1) * (_sectors + 1) + j + 1);

        // Both triangles are CW from outside; degenerate at poles are harmless (zero area)
        indices.insert(indices.end(), {v0, v2, v3});
        indices.insert(indices.end(), {v0, v3, v1});
      }
    }

    sphere.setIndices(indices, _params.usage, _params.saveCPUSide);
  } // indices

  return sphere;
}
//3D

//2D
Mesh MeshCreator::Triangle(CreateParams _params) {
  Mesh triangle;
  triangle();

  triangle.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f, 0,  .5f}, _params.transform), {1,1,1,1}, { 0,0}, {0,1,0}},
    Mesh::Vertex{Transform::Apply({0.0f, 0, -.5f}, _params.transform), {1,1,1,1}, {.5,1}, {0,1,0}},
    Mesh::Vertex{Transform::Apply({ .5f, 0,  .5f}, _params.transform), {1,1,1,1}, { 1,0}, {0,1,0}},
  }, _params.usage, _params.saveCPUSide);
  triangle.setIndices({0,1,2}, _params.usage, _params.saveCPUSide);

  return triangle;
}
Mesh MeshCreator::Quad(CreateParams _params) {
  Mesh quad;
  quad();

  quad.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f, 0,  .5f}, _params.transform), {1,1,1,1}, {0,0}, {0,1,0}},
    Mesh::Vertex{Transform::Apply({-.5f, 0, -.5f}, _params.transform), {1,1,1,1}, {0,1}, {0,1,0}},
    Mesh::Vertex{Transform::Apply({ .5f, 0, -.5f}, _params.transform), {1,1,1,1}, {1,1}, {0,1,0}},
    Mesh::Vertex{Transform::Apply({ .5f, 0,  .5f}, _params.transform), {1,1,1,1}, {1,0}, {0,1,0}},
  }, _params.usage, _params.saveCPUSide);
  quad.setIndices({0,1,2, 0,2,3}, _params.usage, _params.saveCPUSide);

  return quad;
}
Mesh MeshCreator::Circle(float _radius, size_t _faces, CreateParams _params) {
  Mesh circle;
  circle();

  if(_faces == 0) return circle;

  size_t perimVertices = _faces + 1;

  { //vertices
    std::vector<Mesh::Vertex> vertices;
    vertices.reserve(1 + perimVertices);
    vertices.push_back(Mesh::Vertex{{0,0,0}, {1,1,1,1}, {.5f,.5f}, {0,1,0}});

    const float phiDif = glm::two_pi<float>() / static_cast<float>(perimVertices);
    for(size_t i = 0; i < perimVertices; i++) {
      float angle = phiDif * i;

      const glm::vec2 pos = {glm::cos(angle), glm::sin(angle)};
      vertices.push_back(Mesh::Vertex{{pos.x * _radius, 0, pos.y *_radius}, {1,1,1,1}, {.5f + pos.x, .5f + pos.y}, {0,1,0}});
    }

    circle.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } //vertices
  { //indices
    std::vector<Mesh::Index> indices;
    indices.reserve(3 * _faces);

    for(size_t i = 0; i <= _faces; i++) {
      indices.insert(indices.end(),
      {
        static_cast<Mesh::Index>(0),
        static_cast<Mesh::Index>(i + 1),
        static_cast<Mesh::Index>(((i + 1) % perimVertices) + 1)
      });
    }

    circle.setIndices(indices, _params.usage, _params.saveCPUSide);
  } //indices

  return circle;
}
//2D

//Gizmos
Mesh MeshCreator::WireCube(CreateParams _params) {
  Mesh wireCube;
  wireCube();

  wireCube.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f,-.5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f, .5f}, _params.transform), {1,1,1,1}},

    Mesh::Vertex{Transform::Apply({-.5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
  }, _params.usage, _params.saveCPUSide);
  wireCube.setIndices({
    0,1, 3,2, 4,5, 7,6, //vertical
    0,3, 3,7, 7,4, 4,0, //bottom winding
    1,2, 2,6, 6,5, 5,1, //top winding
  }, _params.usage, _params.saveCPUSide);

  return wireCube;
}
Mesh MeshCreator::WireCircle(float _radius, size_t _edges, CreateParams _params) {
  Mesh wireSphere;
  wireSphere();

  if(_edges == 0) return wireSphere;

  size_t perimVertices = _edges + 1;

  { //vertices
    std::vector<Mesh::Vertex> vertices;
    vertices.reserve(perimVertices);

    const float phiDif = glm::two_pi<float>() / static_cast<float>(perimVertices);
    for(size_t i = 0; i < perimVertices; i++) {
      float angle = phiDif * i;

      vertices.push_back(Mesh::Vertex{{glm::cos(angle) * _radius, 0, glm::sin(angle) *_radius}, {1,1,1,1}});
    }

    wireSphere.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } //vertices
  { //indices
    std::vector<Mesh::Index> indices;
    indices.reserve(2 * _edges);

    for(size_t i = 0; i <= _edges; i++) {
      indices.insert(indices.end(),
      {
        static_cast<Mesh::Index>(i),
        static_cast<Mesh::Index>(((i + 1) % perimVertices))
      });
    }

    wireSphere.setIndices(indices, _params.usage, _params.saveCPUSide);
  } //indices

  return wireSphere;
}
Mesh MeshCreator::WireSphere(float _radius, size_t _edges, CreateParams _params) {
  Mesh wireSphere;
  wireSphere();

  if(_edges == 0) return wireSphere;

  const Mesh wireCircle = WireCircle(_radius, _edges);

  size_t perimVertices = _edges + 1;

  { //vertices
    const std::vector<Mesh::Vertex> &wireCircleVertices = wireCircle.getVertices();
    std::vector<Mesh::Vertex> vertices;
    vertices.reserve(wireCircleVertices.size() * 3);

    static const glm::quat rotations[3] = {
      glm::quat(),
      glm::angleAxis(glm::radians(90.0f), glm::vec3{1,0,0}),
      glm::angleAxis(glm::radians(90.0f), glm::vec3{0,0,1}),
    };

    for(size_t i = 0; i < 3; i++) {
      vertices.insert(vertices.end(), wireCircleVertices.begin(), wireCircleVertices.end());

      if(i == 0) continue;

      const glm::mat4 matrix = Transform(glm::vec3(0), rotations[i], glm::vec3(1)).getModelMatrix();
      for(size_t j = 0; j < perimVertices; j++) {
        Mesh::Vertex &vertex = vertices[perimVertices * i + j];

        glm::vec3 &pos = vertex.position;
        pos = Transform::Apply(pos, matrix);
      }
    }

    wireSphere.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } //vertices
  { //indices
    const std::vector<Mesh::Index> &wireCircleIndices = wireCircle.getIndices();
    std::vector<Mesh::Index> indices;
    indices.reserve(wireCircleIndices.size() * 3);

    for(size_t i = 0; i < 3; i++) {
      indices.insert(indices.end(), wireCircleIndices.begin(), wireCircleIndices.end());

      for(size_t j = 0; j < wireCircleIndices.size(); j++) {
        Mesh::Index &index = indices[wireCircleIndices.size() * i + j];
        index = perimVertices * i + index;
      }
    }

    wireSphere.setIndices(indices, _params.usage, _params.saveCPUSide);
  } //indices

  return wireSphere;
}
//Gizmos