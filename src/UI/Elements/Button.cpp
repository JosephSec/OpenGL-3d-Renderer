#include <UI/Elements/Button.hpp>
using namespace UI;

#include <UI/Core.hpp>

#include <SFML/Graphics/RectangleShape.hpp>

#include <iostream>


//PushButton
void PushButton::update(float _dt) {}
void PushButton::draw() {
  const sf::FloatRect globalRect = getGlobalRect();

  sf::RectangleShape shape(globalRect.size);
  shape.setPosition(globalRect.position);
  shape.setFillColor(m_color);
  Core::window->draw(shape);
}
void PushButton::destroy() {
  for(int i = 0; i < Core::buttons.size(); i++) {
    if(Core::buttons[i] != this) continue;

    Core::buttons.erase(Core::buttons.begin() + i);
  }

  delete this;
}

bool PushButton::tryPress(const sf::Vector2i _mousePos) noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_pressEvent) return m_pressEvent(const_cast<PushButton*>(this));
    return true;
  }
  return false;
}
bool PushButton::tryRelease(const sf::Vector2i _mousePos) noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(m_releaseWithMouse == false || globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_releaseEvent) return m_releaseEvent(const_cast<PushButton*>(this));
    return true;
  }
  return false;
}
//PushButton


//ToggleButton
void ToggleButton::update(float _dt) {}
void ToggleButton::draw() {
  sf::Color fillColor = sf::Color::Blue;

  if(m_state != nullptr) fillColor = (*m_state)? m_onColor : m_offColor;
  else std::cout << "[UI ERROR]: ToggleButton has no state pointer attached\n";

  const sf::FloatRect globalRect = getGlobalRect();

  sf::RectangleShape shape(globalRect.size);
  shape.setPosition(globalRect.position);
  shape.setFillColor(fillColor);
  Core::window->draw(shape);
}
void ToggleButton::destroy() {
  for(int i = 0; i < Core::buttons.size(); i++) {
    if(Core::buttons[i] != this) continue;

    Core::buttons.erase(Core::buttons.begin() + i);
  }

  delete this;
}

bool ToggleButton::tryPress(const sf::Vector2i _mousePos) noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_pressEvent) return m_pressEvent(this);
    return true;
  }
  return false;
}
bool ToggleButton::tryRelease(const sf::Vector2i _mousePos) noexcept {
  const sf::FloatRect globalRect = getGlobalRect();
  if(m_releaseWithMouse == false || globalRect.contains(sf::Vector2f{_mousePos})) {
    if(m_state != nullptr) setState(!getState());
    if(m_releaseEvent) return m_releaseEvent(this);
    return true;
  }
  return false;
}
//ToggleButton
