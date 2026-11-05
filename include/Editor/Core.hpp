#pragma once

#include <SFML/Graphics/Font.hpp>


namespace Editor {
  class Core {
  public:
    static sf::Font font;


    static void init(sf::Font _font);

    static void update(float _dt);

    static void draw();
  };
}