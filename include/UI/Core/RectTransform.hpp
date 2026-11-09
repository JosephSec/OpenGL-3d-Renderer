#pragma once

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Rect.hpp>

#include <UI/API.hpp>


namespace UI {
  enum class AnchorPosition {
    TopLeft,
    TopMiddle,
    TopRight,

    MiddleLeft,
    Center,
    MiddleRight,

    BottomLeft,
    BottomMiddle,
    BottomRight,

    TypeCount //Leave last
  };
  enum class AnchorScale {
    None,
    Horizontal,
    Vertical,
    Fill,

    TypeCount //Leave last
  };


  class UI_API RectTransform {
  public:
    RectTransform(const sf::Vector2f _position = {}, const sf::Vector2f _scale = {});

    void setParent(RectTransform *_parent) noexcept;
    RectTransform *getParent() noexcept;


    void setRect(const sf::FloatRect _rect) noexcept;
    void setPosition(const sf::Vector2f _pos) noexcept;
    void setSize(const sf::Vector2f _size) noexcept;

    sf::FloatRect getLocalRect() const noexcept;
    sf::Vector2f  getLocalPosition() const noexcept;
    sf::Vector2f  getLocalSize() const noexcept;

    sf::FloatRect getGlobalRect() const noexcept;
    sf::Vector2f  getGlobalPosition() const noexcept;
    sf::Vector2f  getGlobalSize() const noexcept;


    void setAnchorPosition(AnchorPosition _anchorPosition) noexcept;
    void setAnchorScale(AnchorScale _anchorScale) noexcept;

    AnchorPosition getAnchorPosition() const noexcept;
    AnchorScale    getAnchorScale() const noexcept;



  private:
    RectTransform *m_parent = nullptr;

    AnchorPosition m_anchorPosition = AnchorPosition::Center;
    AnchorScale    m_anchorScale    = AnchorScale::None;

    sf::FloatRect m_rect = sf::FloatRect{{0,0}, {100,50}};
  };
}
