#pragma once

#include <functional>

#include <SFML/Graphics/Color.hpp>

#include <UI/API.hpp>

#include <UI/Core/Element.hpp>


namespace UI {
  class UI_API Button : public Element {
  public:
    Button(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100}
    ) : Element(_pos, _size) {}
    virtual ~Button() = default;


    inline void setPressEvent(const std::function<bool(Button*)> _event) noexcept {
      m_pressEvent = _event;
    }
    inline void setReleaseEvent(const std::function<bool(Button*)> _event, bool _releaseWithMouse = true) noexcept {
      m_releaseEvent = _event;
      m_releaseWithMouse = _releaseWithMouse;
    }


  protected:
    std::function<bool(Button*)> m_pressEvent = [](Button*) -> bool { return true; };
    std::function<bool(Button*)> m_releaseEvent = [](Button*) -> bool { return true; };
    bool m_releaseWithMouse = true;


    virtual void update(float _dt) override = 0;
    virtual void draw() override = 0;
    virtual void destroy() override = 0;
  };

  class UI_API PushButton : public Button {
  public:
    PushButton(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100},
      const sf::Color _color = sf::Color::White
    ) : Button(_pos, _size), m_color(_color) {}

    inline void setColor(const sf::Color _color) noexcept {
      m_color = _color;
    }
    inline sf::Color getColor() const noexcept {
      return m_color;
    }


  protected:
    sf::Color m_color = sf::Color::White;


    void update(float _dt) override;
    void draw() override;
    void destroy() override;

    bool tryPress(const sf::Vector2i _mousePos) noexcept override;
    bool tryRelease(const sf::Vector2i _mousePos) noexcept override;
  };

  class UI_API ToggleButton : public Button {
  public:
    ToggleButton(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100},
      const sf::Color _onColor = sf::Color::Green,
      const sf::Color _offColor = sf::Color::Red
    ) : Button(_pos, _size), m_onColor(_onColor), m_offColor(_offColor) {}


    inline void attachState(bool *_state) noexcept {
      m_state = _state;
    }

    inline void setOnColor(const sf::Color _color) noexcept {
      m_onColor = _color;
    }
    inline sf::Color getOnColor() const noexcept {
      return m_onColor;
    }
    inline void setOffColor(const sf::Color _color) noexcept {
      m_offColor = _color;
    }
    inline sf::Color getOffColor() const noexcept {
      return m_offColor;
    }

    inline void setState(bool _state) noexcept {
      *m_state = _state;
    }
    inline bool getState() const noexcept {
      return *m_state;
    }


  protected:
    sf::Color m_onColor = sf::Color::Green;
    sf::Color m_offColor = sf::Color::Red;
    bool *m_state = nullptr;


    void update(float _dt) override;
    void draw() override;
    void destroy() override;

    bool tryPress(const sf::Vector2i _mousePos) noexcept override;
    bool tryRelease(const sf::Vector2i _mousePos) noexcept override;
  };
}
