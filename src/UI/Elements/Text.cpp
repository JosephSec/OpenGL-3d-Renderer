#include <UI/Elements/Text.hpp>
using namespace UI;

#include <UI/Core.hpp>

#include <cmath>


Text::Text(
  const sf::Font &_font,
  const sf::Vector2f _pos,
  const sf::Vector2f _size,
  const std::string &_str,
  const sf::Color _fillColor
) : Element(_pos, _size), m_text(_font) {
  m_text.setString(_str);
  m_text.setFillColor(_fillColor);
}

void Text::update(float _dt) {}
void Text::draw() {
  const sf::FloatRect globalRect = getGlobalRect();

  if(m_autoFit && (m_fitDirty || globalRect.size != m_fittedSize)) {
    m_FitToRect();
    m_fittedSize = globalRect.size;
    m_fitDirty = false;
  }

  const sf::FloatRect bounds = m_text.getLocalBounds();
  const sf::Vector2f factor = m_AllignmentFactor();

  const sf::Vector2f origin = bounds.position + bounds.size.componentWiseMul(factor);
  const sf::Vector2f target = globalRect.position + globalRect.size.componentWiseMul(factor);

  m_text.setOrigin({std::round(origin.x), std::round(origin.y)});
  m_text.setPosition({std::round(target.x), std::round(target.y)});

  Core::window->draw(m_text);
}
void Text::destroy() {
  delete this;
}


sf::Vector2f Text::m_AllignmentFactor() const noexcept {
  switch(m_allignment) {
    case Allignment::TopLeft:      return {0.0f, 0.0f};
    case Allignment::TopMiddle:    return {0.5f, 0.0f};
    case Allignment::TopRight:     return {1.0f, 0.0f};
    case Allignment::MiddleLeft:   return {0.0f, 0.5f};
    case Allignment::Center:       return {0.5f, 0.5f};
    case Allignment::MiddleRight:  return {1.0f, 0.5f};
    case Allignment::BottomLeft:   return {0.0f, 1.0f};
    case Allignment::BottomMiddle: return {0.5f, 1.0f};
    case Allignment::BottomRight:  return {1.0f, 1.0f};
  }
  return {0.0f, 0.0f};
}
void Text::m_FitToRect() noexcept {
  static constexpr unsigned int minSize = 1;
  static constexpr unsigned int maxSize = 512;

  const sf::Vector2f rectSize = getGlobalRect().size;
  if(rectSize.x <= 0 || rectSize.y <= 0) return;

  const sf::FloatRect bounds = m_text.getLocalBounds();
  if(bounds.size.x <= 0 || bounds.size.y <= 0) return; // empty or whitespace-only string

  const auto fits = [&]() {
    const sf::FloatRect b = m_text.getLocalBounds();
    return b.size.x <= rectSize.x && b.size.y <= rectSize.y;
  };

  // Estimate: bounds scale almost linearly with character size
  const float scale = std::min(rectSize.x / bounds.size.x, rectSize.y / bounds.size.y);
  const float estimate = static_cast<float>(m_text.getCharacterSize()) * scale;
  unsigned int size = static_cast<unsigned int>(std::clamp(estimate, float(minSize), float(maxSize)));
  m_text.setCharacterSize(size);

  // Correct: the estimate can be off by a pixel or two
  while(size > minSize && !fits()) m_text.setCharacterSize(--size);
  while(size < maxSize) {
    m_text.setCharacterSize(size + 1);
    if(!fits()) {
      m_text.setCharacterSize(size);
      break;
    }
    ++size;
  }
}
