#include <UI/Core.hpp>
using namespace UI;

#include <UI/Elements/Square.hpp>

#include <iostream>


sf::RenderWindow *Core::window = nullptr;
sf::Vector2u Core::windowSize = {};

sf::Font Core::font;

RectTransform Core::baseRectTransform;
std::vector<Element*> Core::elements;

std::vector<Button*> Core::buttons;
Button *Core::pressedButton = nullptr;


void Core::init(sf::RenderWindow *_window, const std::filesystem::path &_fontFile) {
  if(_window == nullptr) {
    std::cout << "[UI ERROR]: window pointer is null\n";
    return;
  }

  window = _window;
  windowSize = window->getSize();

  if(font.openFromFile(_fontFile) == false) {
    std::cout << "[UI ERROR]: font filed was not found or could not be opened (" << _fontFile.string() << ")\n";
    return;
  }
  
  baseRectTransform.setSize(sf::Vector2f{windowSize});
}

void Core::update(float _dt) {
  windowSize = window->getSize();

  baseRectTransform.setSize(sf::Vector2f{windowSize});

  for(Element *element : elements) element->update(_dt);
}

void Core::draw() {
  for(Element *element : elements) element->draw();
}

void Core::end() {
  window = nullptr;

  for(Element *element : elements) delete element;

  pressedButton = nullptr;
}


void Core::HandleLMBPress(const sf::Vector2i _mousePos) {
  for(int i = static_cast<int>(buttons.size()) - 1; i >= 0; --i) {
    Button *button = buttons[i];
    if(button->tryPress(_mousePos) == true) {
      pressedButton = button;
      break;
    }
  }
}
void Core::HandleLMBRelease(const sf::Vector2i _mousePos) {
  if(pressedButton != nullptr) {
    pressedButton->tryRelease(_mousePos);
    pressedButton = nullptr;
  }
}
