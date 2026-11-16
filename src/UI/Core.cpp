#include <UI/Core.hpp>
using namespace UI;

#include <UI/Elements/Square.hpp>

#include <iostream>


sf::RenderWindow *Core::window = nullptr;
sf::Vector2u Core::windowSize = {};

sf::Font Core::font;

Square Core::baseElement;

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
    std::cout << "[UI ERROR]: font file was not found or could not be opened (" << _fontFile.string() << ")\n";
    return;
  }

  baseElement.setColor(sf::Color::Transparent);
  baseElement.setSize(sf::Vector2f{windowSize});
}

void Core::update(float _dt) {
  windowSize = window->getSize();

  baseElement.setSize(sf::Vector2f{windowSize});
  baseElement.updateNode(_dt);
}

void Core::draw() {
  baseElement.drawNode();
}

void Core::end() {
  window = nullptr;
  
  baseElement.destroyNode();

  pressedButton = nullptr;
}


void Core::HandleLMBPress(const sf::Vector2i _mousePos) {
  for(int i = static_cast<int>(buttons.size()) - 1; i >= 0; --i) {
    Button *button = buttons[i];
    if(button->tryPressNode(_mousePos) == true) {
      pressedButton = button;
      break;
    }
  }
}
void Core::HandleLMBRelease(const sf::Vector2i _mousePos) {
  if(pressedButton != nullptr) {
    pressedButton->tryReleaseNode(_mousePos);
    pressedButton = nullptr;
  }
}
