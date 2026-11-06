#include <Editor/Core.hpp>
using namespace Editor;

#include <System.hpp>

#include <Renderer/Hardware/Monitor.hpp>

#include <Renderer/Core.hpp>

#include <iostream>


sf::Font Core::font;

std::vector<UI::Button> Core::buttons;
std::vector<sf::Texture> Core::textures;


void Core::init(sf::Font _font) {
  font = _font;

  sf::Texture tex; bool __ = tex.loadFromFile(System::PATH+"/assets/ui/PerformanceOverlayIcon.png");
  textures.push_back(tex);

  buttons.push_back(UI::Button(glm::vec4{10,10, 30,30}, glm::vec4{0.2f,0.2f,0.2f,1}));
  buttons.back().setTexture(&textures.back());
  buttons.back().setAction([](UI::Button &_b) {
    const bool state = _b.getState();
    _b.setColor(state? glm::vec4{0.8f,0.8f,0.8f,1} : glm::vec4{0.2f,0.2f,0.2f,1});
  });
}

void Core::update(float _dt) {
  { //Check if window moved
    static sf::Vector2i windowLastPosition = Renderer::Core::window->getPosition();
    const sf::Vector2i windowCurrentPosition = Renderer::Core::window->getPosition();
    if(windowCurrentPosition != windowLastPosition) {
      windowLastPosition = windowCurrentPosition;
      Renderer::Monitor::RefreshRate = Renderer::Monitor::GetCurrentMonitorRefreshRate();
    }
  } //Check if window moved
}

void Core::draw() {
  for(const UI::Button &b : buttons) b.draw();
}


void Core::HandleLeftClick(const glm::ivec2 _mousePos) {
  for(int i = static_cast<int>(buttons.size()) - 1; i >= 0; i--) {
    std::cout << "trying button click: " << i << "...\n";

    if(buttons[i].tryClick(_mousePos) == true) {
      std::cout << "button clicked\n";
      break;
    }
  }
}
