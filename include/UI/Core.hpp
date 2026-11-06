#pragma once

#include <filesystem>

#include <SFML/Graphics/Font.hpp>

#include <UI/Core/RectTransform.hpp>


namespace UI {
  class Core {
  public:
    static sf::Font font;

    static RectTransform baseRectTransform;


    static void init(const std::filesystem::path &_path);

    static void update(float _dt = 0);

    static void draw();
  };
}