#pragma once

#include <filesystem>
#include <vector>

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include <UI/API.hpp>

#include <UI/Core/RectTransform.hpp>
#include <UI/Core/Element.hpp>
#include <UI/Elements/Button.hpp>
#include <UI/Elements/Square.hpp>


namespace UI {
  class UI_API Core {
  public:
    static sf::RenderWindow *window;
    static sf::Vector2u windowSize;

    static sf::Font font;

    static Square baseElement;

    static std::vector<Button*> buttons;
    static Button *pressedButton;


    static void init(sf::RenderWindow *_window, const std::filesystem::path &_fontFile);

    static void update(float _dt = 0);

    static void draw();

    static void end();


    template <typename T, typename... Args>
    static T *CreateButton(Args&&... args) {
      T *newButton = new T(std::forward<Args>(args)...);
      buttons.push_back(newButton);
      return newButton;
    }


    static void HandleLMBPress(const sf::Vector2i _mousePos);
    static void HandleLMBRelease(const sf::Vector2i _mousePos);
  };
}
