#pragma once

#include <SFML/Graphics/Color.hpp>

#include <UI/API.hpp>

#include <UI/Core/Element.hpp>


namespace UI {
  class UI_API Square : public Element {
  public:
    Square(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100},
      const sf::Color _color = sf::Color::White
    );

    void setColor(const sf::Color _color) noexcept {
      m_color = _color;
    }
    sf::Color getColor() const noexcept {
      return m_color;
    }


  private:
    sf::Color m_color = sf::Color::White;
    

    void update(float _dt) override;
    void draw() override;
    void destroy() override;

    bool tryPress(const sf::Vector2i _mousePos) noexcept override { return false; }
    bool tryRelease(const sf::Vector2i _mousePos) noexcept override { return false; }
  };
}
