#include <Renderer/Utils/MeshCreator.hpp>
using namespace Renderer;


void MeshCreator::SetMeshColor(Mesh &_mesh, const glm::vec4 _color) {
  _mesh.editVertices([&_color](std::vector<Mesh::Vertex> _vertices) {
    for(Mesh::Vertex &vertex : _vertices) {
      vertex.color = _color;
    }
    return _vertices;
  });
}


//3D
Mesh MeshCreator::Cube(CreateParams _params) {
  Mesh cube;
  cube();

  std::vector<Mesh::Vertex> vertices = {
    Mesh::Vertex{Transform::Apply({-.5f,-.5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f, .5f}, _params.transform), {1,1,1,1}},
    
    Mesh::Vertex{Transform::Apply({-.5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
  };
  std::vector<Mesh::Index> indices = {
    0,1,2, 0,2,3, //+z
    7,6,5, 7,5,4, //-z

    0,3,7, 0,7,4, //-y
    1,5,6, 1,6,2, //+y

    0,4,5, 0,5,1, //-x
    2,6,7, 2,7,3, //+x
  };

  std::vector<Mesh::Vertex> newVerts;
  const std::vector<glm::vec3> faceNormals = {
    { 0, 0, 1}, { 0, 0,-1},
    { 0,-1, 0}, { 0, 1, 0},
    {-1, 0, 0}, { 1, 0, 0}
  };
  for(int i = 0; i < 6; i++) {
    for(int j = 0; j < 6; j++) {
      newVerts.push_back(vertices[indices[i * 6 + j]]);
      newVerts.back().normal = faceNormals[i];
    }
  }

  cube.setVertices(newVerts, _params.usage, _params.saveCPUSide);
  cube.setIndices(indices, _params.usage, _params.saveCPUSide);

  return cube;
}
Mesh MeshCreator::Cylinder(float _radius, float _height, size_t _faces, CreateParams _params) {
  Mesh cylinder;
  cylinder();

  if(_faces == 0) return cylinder;

  size_t perimVertices = _faces + 1;

  { //vertices
    std::vector<Mesh::Vertex> vertices;
    vertices.reserve(2 * perimVertices + 2);  // +2 for cap centers

    const float phiDif = glm::two_pi<float>() / static_cast<float>(perimVertices);
    for(size_t i = 0; i < perimVertices; i++) {
      float angle = phiDif * i;
      vertices.push_back(Mesh::Vertex{{glm::cos(angle) * _radius, -_height/2.0f, glm::sin(angle) * _radius}, {1,1,1,1}});
      vertices.push_back(Mesh::Vertex{{glm::cos(angle) * _radius,  _height/2.0f, glm::sin(angle) * _radius}, {1,1,1,1}});
    }
    // cap centers
    vertices.push_back(Mesh::Vertex{{0.0f, -_height/2.0f, 0.0f}, {1,1,1,1}});  // index: 2*perimVertices
    vertices.push_back(Mesh::Vertex{{0.0f,  _height/2.0f, 0.0f}, {1,1,1,1}});  // index: 2*perimVertices + 1

    cylinder.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } //vertices
  { //indices
    std::vector<Mesh::Index> indices;
    indices.reserve(12 * perimVertices);  // 6 sides + 3 bottom + 3 top per face

    const Mesh::Index bottomCenter = 2 * perimVertices;
    const Mesh::Index topCenter    = 2 * perimVertices + 1;

    for(size_t i = 0; i < perimVertices; i++) {
      Mesh::Index curBottom  = 2*i;
      Mesh::Index curTop     = 2*i + 1;
      Mesh::Index nextBottom = (2*(i+1)) % (2*perimVertices);
      Mesh::Index nextTop    = nextBottom + 1;

      // sides (flipped)
      indices.insert(indices.end(), {curBottom, nextBottom, curTop});
      indices.insert(indices.end(), {curTop,    nextBottom, nextTop});

      // bottom cap (CCW from below)
      indices.insert(indices.end(), {bottomCenter, nextBottom, curBottom});

      // top cap (CCW from above)
      indices.insert(indices.end(), {topCenter, curTop, nextTop});
    }

    cylinder.setIndices(indices, _params.usage, _params.saveCPUSide);
  } //indices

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
