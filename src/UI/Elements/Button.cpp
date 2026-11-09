#include <UI/Elements/Button.hpp>
using namespace UI;

#include <UI/Core.hpp>

#include <SFML/Graphics/RectangleShape.hpp>


Button::Button(
  const sf::Vector2f _pos,
  const sf::Vector2f _size,
  const sf::Color _color
) : Element(_pos, _size), m_color(_color) {}

void Button::update(float _dt) {}
void Button::draw() {
  const sf::FloatRect globalRect = getGlobalRect();

  sf::RectangleShape shape(globalRect.size);
  shape.setPosition(globalRect.position);
  shape.setFillColor(m_color);
  Core::window->draw(shape);
}

bool Button::tryPress(const sf::Vector2i _mousePos) const noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_pressEvent) return m_pressEvent(const_cast<Button*>(this));
    return true;
  }
  return false;
}
bool Button::tryRelease(const sf::Vector2i _mousePos) const noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_releaseEvent) return m_releaseEvent(const_cast<Button*>(this));
    return true;
  }
  return false;
}
