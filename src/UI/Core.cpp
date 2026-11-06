#include <UI/Core.hpp>
using namespace UI;

#include <Renderer/Core.hpp>

#include <glm/trigonometric.hpp>
#include <iostream>


sf::Font Core::font;

RectTransform Core::baseRectTransform;


void Core::init(const std::filesystem::path &_path) {
  if(font.openFromFile(_path) == false) {
    std::cout << "[UI ERROR]: font filed was not found or could not be opened (" << _path.string() << ")\n";
    return;
  }
}

static float t = 0;
void Core::update(float _dt) {
  t += _dt;

  baseRectTransform.setSize(sf::Vector2f{
    static_cast<float>(Renderer::Core::windowSize.x),
    static_cast<float>(Renderer::Core::windowSize.y)
  });
}

void Core::draw() {
  sf::RectangleShape baseShape(baseRectTransform.getGlobalSize());
  baseShape.setPosition(baseRectTransform.getGlobalPosition());
  baseShape.setFillColor(sf::Color{255,0,0,20});
  Renderer::Core::window->draw(baseShape);

  RectTransform window(AnchorPosition::TopRight, AnchorScale::None);
  window.setParent(&baseRectTransform);
  window.setSize(sf::Vector2f{200,300});
  window.setPosition(sf::Vector2f{50,50});

  sf::RectangleShape windowShape(window.getGlobalSize());
  windowShape.setPosition(window.getGlobalPosition());
  windowShape.setFillColor(sf::Color{50,50,50,255});
  Renderer::Core::window->draw(windowShape);

  Button button(sf::Color{100,100,100,255}, AnchorPosition::TopMiddle, AnchorScale::None);
  button.setParent(&window);
  button.setPosition(sf::Vector2f{0,15});
  button.draw();



  // Button button(sf::Color{50,50,50,255}, AnchorPosition::TopLeft, AnchorScale::None);
  // button.setParent(&baseRectTransform);

  // const float animT = (glm::sin(t) + 1) / 2.0f;
  // button.setPosition(sf::Vector2f{animT, animT} * 50.0f);

  // for(int i = 0; i < static_cast<int>(AnchorPosition::TypeCount); i++) {
  //   button.setAnchorPosition(static_cast<AnchorPosition>(i));
  //   button.draw();
  // }
}
