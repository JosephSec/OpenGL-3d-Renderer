#pragma once

#include <functional>

#include <SFML/Graphics/Color.hpp>

#include <UI/API.hpp>

#include <UI/Core/RectTransform.hpp>
#include <UI/Core/Element.hpp>


namespace UI {
  class UI_API Button : public Element {
  public:
    Button(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100},
      const sf::Color _color = sf::Color::White
    );

    void update(float _dt) override;
    void draw() override;

    bool tryPress(const sf::Vector2i _mousePos) const noexcept;
    bool tryRelease(const sf::Vector2i _mousePos) const noexcept;


    inline void setColor(const sf::Color _color) noexcept {
      m_color = _color;
    }
    inline sf::Color getColor() const noexcept {
      return m_color;
    }

    inline void setPressEvent(const std::function<bool(Button*)> _event) noexcept {
      m_pressEvent = _event;
    }
    inline void setReleaseEvent(const std::function<bool(Button*)> _event) noexcept {
      m_releaseEvent = _event;
    }


  private:
    sf::Color m_color = sf::Color::White;
    std::function<bool(Button*)> m_pressEvent;
    std::function<bool(Button*)> m_releaseEvent;
  };
}
