#pragma once

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Rect.hpp>

#include <UI/API.hpp>


namespace UI {
  enum class Allignment {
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


  class UI_API RectTransform {
  public:
    enum class SizeMode {
      Fixed,
      Horizontal,
      Vertical,
      Fill,

      TypeCount //Leave last
    };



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


    void setAnchorPosition(Allignment _anchorPosition) noexcept;
    void setSizeMode(SizeMode _sizeMode) noexcept;

    Allignment getAnchorPosition() const noexcept;
    SizeMode   getSizeMode() const noexcept;



  protected:
    RectTransform *m_parentRect = nullptr;

    Allignment m_anchorPosition = Allignment::TopLeft;
    SizeMode       m_sizeMode    = SizeMode::Fixed;

    sf::FloatRect m_rect = sf::FloatRect{{0,0}, {100,50}};
  };
}
