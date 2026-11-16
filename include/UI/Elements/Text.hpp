#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>

#include <UI/API.hpp>

#include <UI/Core/RectTransform.hpp>
#include <UI/Core/Element.hpp>


namespace UI {
  class UI_API Text : public Element {
  public:
    Text(
      const sf::Font &_font,
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {100,100},
      const std::string &_str = "",
      const sf::Color _fillColor = sf::Color::White
    );


    inline void setAutoFit(bool _doAutoFit) noexcept {
      m_autoFit = _doAutoFit;
      m_fitDirty = true;
    }
    inline bool getAutoFit() const noexcept {
      return m_autoFit;
    }

    inline void setAllignment(Allignment _allignment) noexcept {
      m_allignment = _allignment;
    }
    inline Allignment getAllignment() const noexcept {
      return m_allignment;
    }

    inline void setString(const std::string &_str) noexcept {
      m_text.setString(_str);
      m_fitDirty = true;
    }
    inline std::string getString() const noexcept {
      return m_text.getString().toAnsiString();
    }

    inline void setFont(const sf::Font &_font) noexcept {
      m_text.setFont(_font);
      m_fitDirty = true;
    }
    inline const sf::Font &getFont() const noexcept {
      return m_text.getFont();
    }

    inline void setCharacterSize(unsigned int _size) noexcept {
      m_text.setCharacterSize(_size);
      m_fitDirty = true;
    }
    inline unsigned int getCharacterSize() noexcept {
      return m_text.getCharacterSize();
    }

    inline void setFillColor(const sf::Color _color) noexcept {
      m_text.setFillColor(_color);
    }
    inline sf::Color getFillColor() const noexcept {
      return m_text.getFillColor();
    }
    inline void setOutlineColor(const sf::Color _color) noexcept {
      m_text.setOutlineColor(_color);
    }
    inline sf::Color getOutlineColor() const noexcept {
      return m_text.getOutlineColor();
    }


  private:
    sf::Vector2f m_AllignmentFactor() const noexcept;
    void m_FitToRect() noexcept;

    void update(float _dt) override;
    void draw() override;
    void destroy() override;

    bool tryPress(const sf::Vector2i _mousePos) noexcept override { return false; }
    bool tryRelease(const sf::Vector2i _mousePos) noexcept override { return false; }


    sf::Text m_text;
    Allignment m_allignment = Allignment::TopLeft;

    bool m_autoFit = true;
    bool m_fitDirty = true;
    sf::Vector2f m_fittedSize = {};
  };
}
