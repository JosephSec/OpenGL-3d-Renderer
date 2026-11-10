#pragma once

#include <vector>

#include <UI/API.hpp>

#include <UI/Core/RectTransform.hpp>


namespace UI {
  class UI_API Element : public RectTransform {
  public:
    Element(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {}
    ): RectTransform(_pos, _size) {}
    
    virtual ~Element() = default;

    virtual void update(float _dt) = 0;
    virtual void draw() = 0;

    virtual bool tryPress(const sf::Vector2i _mousePos) noexcept = 0;
    virtual bool tryRelease(const sf::Vector2i _mousePos) noexcept = 0;
  };
}
