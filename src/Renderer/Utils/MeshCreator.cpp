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

  cube.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f,-.5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f, .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f, .5f}, _params.transform), {1,1,1,1}},
    
    Mesh::Vertex{Transform::Apply({-.5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, .5f,-.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f,-.5f,-.5f}, _params.transform), {1,1,1,1}},
  }, _params.usage, _params.saveCPUSide);
  cube.setIndices({
    0,1,2, 0,2,3, //+z
    7,6,5, 7,5,4, //-z

    0,3,7, 0,7,4, //-y
    1,5,6, 1,6,2, //+y

    0,4,5, 0,5,1, //-x
    2,6,7, 2,7,3, //+x
  }, _params.usage, _params.saveCPUSide);

  return cube;
}
//3D

//2D
Mesh MeshCreator::Triangle(CreateParams _params) {
  Mesh triangle;
  triangle();

  triangle.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f, 0,  .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({0.0f, 0, -.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, 0,  .5f}, _params.transform), {1,1,1,1}},
  }, _params.usage, _params.saveCPUSide);
  triangle.setIndices({0,1,2}, _params.usage, _params.saveCPUSide);

  return triangle;
}
Mesh MeshCreator::Quad(CreateParams _params) {
  Mesh quad;
  quad();

  quad.setVertices({
    Mesh::Vertex{Transform::Apply({-.5f, 0,  .5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({-.5f, 0, -.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, 0, -.5f}, _params.transform), {1,1,1,1}},
    Mesh::Vertex{Transform::Apply({ .5f, 0,  .5f}, _params.transform), {1,1,1,1}},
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
    vertices.push_back(Mesh::Vertex{{0,0,0}, {1,1,1,1}, {.5f,.5f}});

    const float phiDif = glm::two_pi<float>() / static_cast<float>(perimVertices);
    for(size_t i = 0; i < perimVertices; i++) {
      float angle = phiDif * i;

      vertices.push_back(Mesh::Vertex{{glm::cos(angle) * _radius, 0, glm::sin(angle) *_radius}, {1,1,1,1}});
    }
    
    circle.setVertices(vertices, _params.usage, _params.saveCPUSide);
  } //vertices
  { //indices
    std::vector<Mesh::Index> indices;
    indices.reserve(3 * _faces);

    for(size_t i = 0; i <= _faces; i++) {
      indices.insert(indices.end(), {0, i + 1, ((i + 1) % perimVertices) + 1});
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
      indices.insert(indices.end(), {i, (i + 1) % perimVertices});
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

    for(size_t i = 0; i < 3; i++) {
      vertices.insert(vertices.end(), wireCircleVertices.begin(), wireCircleVertices.end());

      glm::mat4x4 matrix;
      glm::vec4 color;
      switch(i) {
        case 0: {
          matrix = Transform().getModelMatrix();
          color = {1,0,0,1};
          break;
        }
        case 1: {
          matrix = Transform({}, glm::angleAxis(glm::radians(90.0f), glm::vec3{1,0,0})).getModelMatrix();
          color = {0,1,0,1};
          break;
        }
        case 2: {
          matrix = Transform({}, glm::angleAxis(glm::radians(90.0f), glm::vec3{0,0,1})).getModelMatrix();
          color = {0,0,1,1};
          break;
        }
      }

      for(size_t j = 0; j < perimVertices; j++) {
        Mesh::Vertex &vertex = vertices[perimVertices + j];
        
        glm::vec3 &pos = vertex.position;
        pos = Transform::Apply(pos, matrix);
  
        vertex.color = {0,1,0,1};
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

      for(size_t j = 0; j <= _edges; j++) {
        Mesh::Index &index = indices[wireCircleIndices.size() * i + j];
        index = perimVertices * i + index;
      }
    }

    wireSphere.setIndices(indices, _params.usage, _params.saveCPUSide);
  } //indices

  return wireSphere;
}
//Gizmos
