#pragma once

#include <glm/vec2.hpp>

#include <SFML/Graphics.hpp>

#include <Renderer/API.hpp>

#include <Renderer/Core/Texture.hpp>


namespace Renderer {
  static constexpr int TEXTURE_UNIT_FALLBACK = 10;


  class RENDER3D_API Core {
  public:
    static void init(bool _enableVSync = true);
    static void initPost(const std::string &_postProcessShader);
    static void initSkybox(const std::string &_skyboxShader);

    static void UpdateWindowSize();
    static void ToggleBorderlessFullscreen();

    static void clear();
    static void display();

    static void end();


    static sf::RenderWindow *window;
    static glm::ivec2 windowSize;
  
  private:
    static bool s_borderless;

    static Texture s_fallbackTex;
  };
}