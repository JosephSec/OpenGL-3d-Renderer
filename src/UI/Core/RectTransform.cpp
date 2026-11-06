#include <UI/Core/RectTransform.hpp>
using namespace UI;

#include <Renderer/Core.hpp>



RectTransform::RectTransform(
  AnchorPosition _anchorPosition,
  AnchorScale    _anchorScale
) : m_anchorPosition(_anchorPosition), m_anchorScale(_anchorScale) {}

void RectTransform::setParent(RectTransform *_parent) noexcept {
  m_parent = _parent;
}
RectTransform *RectTransform::getParent() noexcept {
  return m_parent;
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
  if(m_parent == nullptr) return m_rect;
  return sf::FloatRect{getGlobalPosition(), getGlobalSize()};
}
sf::Vector2f  RectTransform::getGlobalPosition() const noexcept {
  if(m_parent != nullptr) {
    const sf::Vector2f parentGlobalPosition = m_parent->getGlobalPosition();
    const sf::Vector2f parentGlobalSize = m_parent->getGlobalSize();

    switch(m_anchorPosition) {
      case AnchorPosition::TopLeft: {
        return parentGlobalPosition + m_rect.position;
      }
      case AnchorPosition::TopMiddle: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{(parentGlobalSize.x - globalSize.x) / 2.0f, 0} +
          m_rect.position;
      }
      case AnchorPosition::TopRight: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{parentGlobalSize.x - globalSize.x, 0} +
          sf::Vector2f{-m_rect.position.x, m_rect.position.y};
      }
    
      case AnchorPosition::MiddleLeft: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{0, (parentGlobalSize.y - globalSize.y) / 2.0f} +
          m_rect.position;
      }
      case AnchorPosition::Center: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          (parentGlobalSize - globalSize) / 2.0f +
          m_rect.position;
      }
      case AnchorPosition::MiddleRight: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{parentGlobalSize.x - globalSize.x, (parentGlobalSize.y - globalSize.y) / 2.0f} +
          sf::Vector2f{-m_rect.position.x, m_rect.position.y};
      }
    
      case AnchorPosition::BottomLeft: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{0, parentGlobalSize.y - globalSize.y} +
          sf::Vector2f{m_rect.position.x, -m_rect.position.y};
      }
      case AnchorPosition::BottomMiddle: {
        const sf::Vector2f globalSize = getGlobalSize();

        return
          parentGlobalPosition +
          sf::Vector2f{(parentGlobalSize.x - globalSize.x) / 2.0f, parentGlobalSize.y - globalSize.y} +
          sf::Vector2f{m_rect.position.x, -m_rect.position.y};
      }
      case AnchorPosition::BottomRight: {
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
  // if(m_parent == nullptr)
  return m_rect.size;
}


void RectTransform::setAnchorPosition(AnchorPosition _anchorPosition) noexcept {
  m_anchorPosition = _anchorPosition;
}
void RectTransform::setAnchorScale(AnchorScale _anchorScale) noexcept {
  m_anchorScale = _anchorScale;
}

AnchorPosition RectTransform::getAnchorPosition() const noexcept {
  return m_anchorPosition;
}
AnchorScale RectTransform::getAnchorScale() const noexcept {
  return m_anchorScale;
}



void Button::draw() const {
  const sf::FloatRect globalRect = getGlobalRect();

  sf::RectangleShape shape(globalRect.size);
  shape.setPosition(globalRect.position);
  shape.setFillColor(m_color);
  Renderer::Core::window->draw(shape);
}