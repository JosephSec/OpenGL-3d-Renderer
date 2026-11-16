#include <UI/Elements/Square.hpp>
using namespace UI;

#include <UI/Core.hpp>

#include <SFML/Graphics/RectangleShape.hpp>


Square::Square(
  const sf::Vector2f _pos,
  const sf::Vector2f _size,
  const sf::Color _color
) : Element(_pos, _size), m_color(_color) {}

void Square::update(float _dt) {}
void Square::draw() {
  const sf::FloatRect globalRect = getGlobalRect();

  sf::RectangleShape shape(globalRect.size);
  shape.setPosition(globalRect.position);
  shape.setFillColor(m_color);
  Core::window->draw(shape);
}
void Square::destroy() {
  delete this;
}
