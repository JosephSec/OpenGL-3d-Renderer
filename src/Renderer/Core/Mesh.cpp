#include <Renderer/Core/Mesh.hpp>
using namespace Renderer;


static constexpr GLuint INSTANCE_SHADER_LOC = 4;
static constexpr GLuint INSTANCE_BINDING = 1;


Mesh::Mesh() : m_vao(0) {}
Mesh::~Mesh() {
  if(m_vao != 0) glDeleteVertexArrays(1, &m_vao);
}

Mesh::Mesh(Mesh &&_o) {
  m_vertices = std::move(_o.m_vertices);
  m_indices = std::move(_o.m_indices);
  m_instances = std::move(_o.m_instances);

  m_vao         = std::exchange(_o.m_vao, 0);
  m_vbo         = std::move(_o.m_vbo);
  m_ebo         = std::move(_o.m_ebo);
  m_instanceVbo = std::move(_o.m_instanceVbo);
}
Mesh &Mesh::operator=(Mesh &&_o) {
  if(m_vao != 0) glDeleteVertexArrays(1, &m_vao);

  m_vertices = std::move(_o.m_vertices);
  m_indices = std::move(_o.m_indices);
  m_instances = std::move(_o.m_instances);

  m_vao         = std::exchange(_o.m_vao, 0);
  m_vbo         = std::move(_o.m_vbo);
  m_ebo         = std::move(_o.m_ebo);
  m_instanceVbo = std::move(_o.m_instanceVbo);

  return *this;
}


void Mesh::operator()() noexcept {
  if(m_vao != 0) glDeleteVertexArrays(1, &m_vao);

  glCreateVertexArrays(1, &m_vao);

  m_vbo();
  m_ebo();
  m_instanceVbo();


  glVertexArrayVertexBuffer(m_vao, 0, m_vbo.id(), 0, sizeof(Vertex));
  glVertexArrayElementBuffer(m_vao, m_ebo.id());


  glEnableVertexArrayAttrib(m_vao, 0);
  glVertexArrayAttribFormat(m_vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
  glVertexArrayAttribBinding(m_vao, 0, 0);

  glEnableVertexArrayAttrib(m_vao, 1);
  glVertexArrayAttribFormat(m_vao, 1, 4, GL_FLOAT, GL_FALSE, offsetof(Vertex, color));
  glVertexArrayAttribBinding(m_vao, 1, 0);

  glEnableVertexArrayAttrib(m_vao, 2);
  glVertexArrayAttribFormat(m_vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, uv));
  glVertexArrayAttribBinding(m_vao, 2, 0);

  glEnableVertexArrayAttrib(m_vao, 3);
  glVertexArrayAttribFormat(m_vao, 3, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
  glVertexArrayAttribBinding(m_vao, 3, 0);


  glVertexArrayVertexBuffer(m_vao, INSTANCE_BINDING, m_instanceVbo.id(), 0, sizeof(glm::mat4));
  glVertexArrayBindingDivisor(m_vao, INSTANCE_BINDING, 1);

  for(int i = 0; i < 4; i++) {
    GLuint loc = INSTANCE_SHADER_LOC + i;
    glVertexArrayAttribFormat(m_vao, loc, 4, GL_FLOAT, GL_FALSE, i * sizeof(glm::vec4));
    glVertexArrayAttribBinding(m_vao, loc, INSTANCE_BINDING);
  }
}

void Mesh::use() const noexcept {
  glBindVertexArray(m_vao);
}
void Mesh::draw(GLenum _mode) const noexcept {
  if(getIsInstanced() == true) glDrawElementsInstanced(_mode, m_ebo.size() / sizeof(Index), GL_INDEX_TYPE, nullptr, m_instanceVbo.size() / sizeof(glm::mat4));
  else glDrawElements(_mode, m_ebo.size() / sizeof(Index), GL_INDEX_TYPE, nullptr);
}


void Mesh::setVertices(std::vector<Vertex> &&_vertices, GLenum _usage, bool _saveCPUSide) noexcept {
  m_vbo.upload(_vertices.size() * sizeof(Vertex), _vertices.data(), _usage);

  if(_saveCPUSide == true) m_vertices = std::move(_vertices);
  else m_vertices.clear();
}
void Mesh::setIndices(std::vector<Index> &&_indices, GLenum _usage, bool _saveCPUSide) noexcept {
  m_ebo.upload(_indices.size() * sizeof(Index), _indices.data(), _usage);

  if(_saveCPUSide == true) m_indices = std::move(_indices);
  else m_indices.clear();
}
void Mesh::setInstances(std::vector<glm::mat4> &&_instances, GLenum _usage, bool _saveCPUSide) noexcept {
  const bool hasInstances = _instances.empty() == false;

  m_instanceVbo.upload(_instances.size() * sizeof(glm::mat4), _instances.data(), _usage);

  for(int i = 0; i < 4; i++) {
    GLuint loc = INSTANCE_SHADER_LOC + i;
    if(hasInstances) glEnableVertexArrayAttrib(m_vao, loc);
    else             glDisableVertexArrayAttrib(m_vao, loc);
  }

  if(_saveCPUSide == true) m_instances = std::move(_instances);
  else m_instances.clear();
}
void Mesh::setInstances(std::vector<Transform> &&_instances, GLenum _usage, bool _saveCPUSide) noexcept {
  std::vector<glm::mat4> mat4_instances(_instances.size());
  for(size_t i = 0; i < mat4_instances.size(); i++) {
    mat4_instances[i] = _instances[i].getModelMatrix();
  }

  setInstances(mat4_instances, _usage, _saveCPUSide);
}
