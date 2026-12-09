#include <Renderer/Core/MeshRenderer.hpp>
using namespace Renderer;

#include <Renderer/Core.hpp>


MeshRenderer::MeshRenderer(GLenum _drawType)
: m_transforms(1), m_textures(MAX_TEXTURES, nullptr), m_drawMode(_drawType) {}


void MeshRenderer::draw() const noexcept {
  if(m_mesh.get() == nullptr || m_shader.get() == nullptr) return;

  m_shader->use();
  m_shader->setUniform("uModel", getTransform().getModelMatrix());
  m_shader->setUniform("uInstanced", m_transforms.size() > 1);


  if(const std::shared_ptr<Texture> tex = getTexture(TextureType::Albedo)) {
    m_shader->setUniform("uAlbedoTex", 11);
    tex->bindUnit(11);
  } else m_shader->setUniform("uAlbedoTex", 10);
  if(const std::shared_ptr<Texture> tex = getTexture(TextureType::Normal)) {
    m_shader->setUniform("uNormalTex", 12);
    tex->bindUnit(12);
  } else m_shader->setUniform("uNormalTex", 10);

  for(int i = 0; i < MAX_TEXTURES - static_cast<int>(TextureType::Count); i++) {
    const std::string uniformStr = "uTextures[" + std::to_string(i) + "]";
    if(const std::shared_ptr<Texture> tex = getTexture(i)) {
      const unsigned int loc = 11 + static_cast<int>(TextureType::Count) + i;
      m_shader->setUniform(uniformStr, loc);
      tex->bindUnit(loc);
    }
  }


  m_cullBackFace? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);

  m_mesh->use();
  m_mesh->draw(m_drawMode);
}
