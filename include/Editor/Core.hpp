#pragma once

#include <vector>

#include <SFML/Graphics/Font.hpp>

#include <UI/Button.hpp>


namespace Editor {
  class Core {
  public:
    static sf::Font font;

    static std::vector<UI::Button> buttons;
    static std::vector<sf::Texture> textures;


    static void init(sf::Font _font);

    static void update(float _dt);

    static void draw();


    static void HandleLeftClick(const glm::ivec2 _mousePos);
  };
}