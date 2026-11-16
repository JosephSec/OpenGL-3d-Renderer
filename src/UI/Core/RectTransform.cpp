#include <UI/Core/RectTransform.hpp>
using namespace UI;

#include <Renderer/Core.hpp>



RectTransform::RectTransform(
  const sf::Vector2f _pos,
  const sf::Vector2f _siz
) : m_rect(_pos, _siz) {}

void RectTransform::setParent(RectTransform *_parent) noexcept {
  m_parentRect = _parent;
}
RectTransform *RectTransform::getParent() noexcept {
  return m_parentRect;
}


void RectTransform::setRect(const sf::FloatRect _rect) noexcept {
  m_rect = _rect;
}
void RectTransform::setPosition(const sf::Vector2f _pos) noexcept {
  m_rect.position = _pos;
}
void RectTransform::setSize(const sf::Vector2f _size) noexcept {
  m_rect.size = _size;
}

sf::FloatRect RectTransform::getLocalRect() const noexcept {
  return m_rect;
}
sf::Vector2f  RectTransform::getLocalPosition() const noexcept {
  return m_rect.position;
}
sf::Vector2f  RectTransform::getLocalSize() const noexcept {
  return m_rect.size;
}

sf::FloatRect RectTransform::getGlobalRect() const noexcept {
  if(m_parentRect == nullptr) return m_rect;
  return sf::FloatRect{getGlobalPosition(), getGlobalSize()};
}
sf::Vector2f  RectTransform::getGlobalPosition() const noexcept {
  if(m_parentRect != nullptr) {
    const sf::Vector2f parentGlobalPosition = m_parentRect->getGlobalPosition();
    const sf::Vector2f parentGlobalSize = m_parentRect->getGlobalSize();

    switch(m_anchorPosition) {
      case Allignment::TopLeft: {
        return parentGlobalPosition + m_rect.position;
      }
      case Allignment::TopMiddle: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{(parentGlobalSize.x - globalSize.x) / 2.0f, 0} +
          m_rect.position;
      }
      case Allignment::TopRight: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{parentGlobalSize.x - globalSize.x, 0} +
          sf::Vector2f{-m_rect.position.x, m_rect.position.y};
      }
    
      case Allignment::MiddleLeft: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{0, (parentGlobalSize.y - globalSize.y) / 2.0f} +
          m_rect.position;
      }
      case Allignment::Center: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          (parentGlobalSize - globalSize) / 2.0f +
          m_rect.position;
      }
      case Allignment::MiddleRight: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{parentGlobalSize.x - globalSize.x, (parentGlobalSize.y - globalSize.y) / 2.0f} +
          sf::Vector2f{-m_rect.position.x, m_rect.position.y};
      }
    
      case Allignment::BottomLeft: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{0, parentGlobalSize.y - globalSize.y} +
          sf::Vector2f{m_rect.position.x, -m_rect.position.y};
      }
      case Allignment::BottomMiddle: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{(parentGlobalSize.x - globalSize.x) / 2.0f, parentGlobalSize.y - globalSize.y} +
          sf::Vector2f{m_rect.position.x, -m_rect.position.y};
      }
      case Allignment::BottomRight: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          parentGlobalSize - globalSize -
          m_rect.position;
      }
    }
  }

  return m_rect.position;
}
sf::Vector2f  RectTransform::getGlobalSize() const noexcept {
  // if(m_parentRect == nullptr)
  return m_rect.size;
}


void RectTransform::setAnchorPosition(Allignment _anchorPosition) noexcept {
  m_anchorPosition = _anchorPosition;
}
void RectTransform::setSizeMode(SizeMode _sizeMode) noexcept {
  m_sizeMode = _sizeMode;
}

Allignment RectTransform::getAnchorPosition() const noexcept {
  return m_anchorPosition;
}
RectTransform::SizeMode RectTransform::getSizeMode() const noexcept {
  return m_sizeMode;
}
