#include <Editor/Core.hpp>
using namespace Editor;

#include <Editor/UI/PerformanceOverlay.hpp>
#include <Renderer/Hardware/Monitor.hpp>

#include <Renderer/Core.hpp>


sf::Font Core::font;


void Core::init(sf::Font _font) {
  UI::PerformanceOverlay::init();
  font = _font;
}

void Core::update(float _dt) {
  UI::PerformanceOverlay::update(_dt);

  { //Check if window moved
    static sf::Vector2i windowLastPosition = Renderer::Core::window->getPosition();
    const sf::Vector2i windowCurrentPosition = Renderer::Core::window->getPosition();
    if(windowCurrentPosition != windowLastPosition) {
      windowLastPosition = windowCurrentPosition;
      Renderer::Monitor::RefreshRate = Renderer::Monitor::GetCurrentMonitorRefreshRate();
      UI::PerformanceOverlay::fpsGraph.max = Renderer::Monitor::RefreshRate;
    }
  } //Check if window moved
}

void Core::draw() {
  UI::PerformanceOverlay::draw(font);
}