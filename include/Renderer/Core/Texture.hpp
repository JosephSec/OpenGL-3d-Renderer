#pragma once

#include <filesystem>
#include <glm/vec2.hpp>

#include <Renderer/API.hpp>

#include <GL/glew.h>


namespace Renderer {
  class RENDER3D_API Texture {
  public:
    Texture() : m_id(0), m_internalFormat(GL_RGBA8), m_levels(1), m_size(glm::ivec2{0,0}) {}
    Texture(const glm::ivec2 _size, GLenum _internalFormat = GL_RGBA8, GLsizei _levels = 1);
    Texture(const std::filesystem::path &_imgFile);
    ~Texture();

    Texture(Texture &&_o);
    Texture &operator=(Texture &&_o);

    Texture(Texture &) = delete;
    Texture &operator=(Texture &) = delete;


    void uploadImage(const void *_pixels, GLenum _format, GLenum _type, int _level);
    void readImage(void *_pixels, GLenum _format, GLenum _type, GLsizei _bufSize, int _level) const;

    void bindUnit(GLuint _unit) const noexcept;
    void generateMipmaps() const noexcept;

    inline GLuint getID() const noexcept {
      return m_id;
    }

    inline glm::ivec2 getSize() const noexcept {
      return m_size;
    }


  private:
    GLuint  m_id = 0;
    GLenum  m_internalFormat = GL_RGBA8;
    GLsizei m_levels = 1;

    glm::ivec2 m_size = glm::ivec2(0);
  };
}