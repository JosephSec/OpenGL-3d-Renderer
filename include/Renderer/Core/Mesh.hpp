#pragma once

#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

#include <Renderer/API.hpp>

#include <Renderer/Core/GPUBuffer.hpp>
#include <Renderer/Core/Transform.hpp>

#include <GL/glew.h>


namespace Renderer {
  class RENDER3D_API Mesh {
  public:
    struct RENDER3D_API Vertex {
    public:
      glm::vec3 position;
      glm::vec4 color;
      glm::vec2 uv;
      glm::vec3 normal;
    };

    using Index = uint32_t;
    static constexpr GLenum GL_INDEX_TYPE = GL_UNSIGNED_INT;



    Mesh();
    ~Mesh();

    Mesh(Mesh &&_o);
    Mesh &operator=(Mesh &&_o);

    Mesh(Mesh &) = delete;
    Mesh &operator=(Mesh &) = delete;


    void operator()() noexcept;

    void use() const noexcept;
    void draw(GLenum _mode = GL_TRIANGLES) const noexcept;


    template <typename F>
    void editVertices(F &&_f) noexcept {
      setVertices(_f(m_vertices), GL_DYNAMIC_DRAW, true);
    }

    template <typename F>
    void editIndices(F &&_f) noexcept {
      setIndices(_f(m_indices), GL_DYNAMIC_DRAW, true);
    }

    template <typename F>
    void editInstances(F &&_f) noexcept {
      setInstances(_f(m_instances), GL_DYNAMIC_DRAW, true);
    }


    void setVertices(std::vector<Vertex> &&_vertices, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept;
    void setIndices(std::vector<Index> &&_indices, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept;
    void setInstances(std::vector<glm::mat4> &&_instances, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept;
    void setInstances(std::vector<Transform> &&_instances, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSize = true) noexcept;

    inline void setVertices(std::vector<Vertex> &_vertices, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept {
      setVertices(std::move(_vertices), _usage, _saveCPUSide);
    }
    inline void setIndices(std::vector<Index> &_indices, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept {
      setIndices(std::move(_indices), _usage, _saveCPUSide);
    }
    inline void setInstances(std::vector<glm::mat4> &_instances, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept {
      setInstances(std::move(_instances), _usage, _saveCPUSide);
    }
    inline void setInstances(std::vector<Transform> &_instances, GLenum _usage = GL_DYNAMIC_DRAW, bool _saveCPUSide = true) noexcept {
      setInstances(std::move(_instances), _usage, _saveCPUSide);
    }



    inline const std::vector<Vertex> &getVertices() const noexcept {
      return m_vertices;
    }
    inline const std::vector<Index> &getIndices() const noexcept {
      return m_indices;
    }

    inline bool getIsInstanced() const noexcept {
      return m_instanceVbo.size() > 0;
    }

    inline uint64_t GetVRAMFootprint() const noexcept {
      return m_vbo.capacity() + m_ebo.capacity();
    }


  private:
    std::vector<Vertex> m_vertices;
    std::vector<Index> m_indices;
    std::vector<glm::mat4> m_instances;


    GLuint m_vao = 0;
    GPUBuffer m_vbo;
    GPUBuffer m_ebo;
    GPUBuffer m_instanceVbo;
  };
}
