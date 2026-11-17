#pragma once

#include <vector>

#include <UI/API.hpp>

#include <UI/Core/RectTransform.hpp>


#include <iostream>


namespace UI {
  class UI_API Element : public RectTransform {
  public:
    bool active = true;
    std::vector<Element*> children;


    Element(
      const sf::Vector2f _pos = {},
      const sf::Vector2f _size = {}
    ) : RectTransform(_pos, _size) {}

    virtual ~Element() = default;


    void setParent(Element *_parent) noexcept {
      if(m_parentElement != nullptr) m_parentElement->removeChild(this);

      for(Element *child : _parent->children) {
        if(child == this) return;
      }

      m_parentElement = _parent;
      m_parentElement->children.push_back(this);

      m_parentRect = m_parentElement;
    }
    inline Element *getParent() noexcept {
      return m_parentElement;
    }

    inline RectTransform *getParentRect() noexcept {
      return m_parentRect;
    }


    void removeChild(Element *_child) noexcept {
      int childCount = children.size();

      if(childCount == 1) {
        children.clear();
        return;
      }

      int homeIndex = -1;
      for(int i = 0; i < childCount; i++) {
        if(children[i] != this) continue;

        homeIndex = i;
        break;
      }

      for(int i = homeIndex; i < childCount; i++) {
        std::swap(children[i], children[i + 1]);
      }
      children.pop_back();
    }

    void destroyNode() {
      for(Element *child : children) child->destroyNode();

      if(m_parentElement != nullptr) m_parentElement->removeChild(this);

      destroy();
    }

    void updateNode(float _dt) {
      if(active == false) return;

      for(Element *child : children) child->updateNode(_dt);
      update(_dt);
    }
    void drawNode() {
      if(active == false) return;

      draw();
      for(Element *child : children) child->drawNode();
    }

    bool tryPressNode(const sf::Vector2i _mousePos) noexcept {
      if(active == false) return false;

      const int childCount = children.size();
      for(int i = childCount - 1; i >= 0; i--) {
        if(children[i]->tryPressNode(_mousePos) == true) return true;
      }

      return tryPress(_mousePos);
    }
    bool tryReleaseNode(const sf::Vector2i _mousePos) noexcept {
      if(active == false) return false;

      const int childCount = children.size();
      for(int i = childCount - 1; i >= 0; i--) {
        if(children[i]->tryReleaseNode(_mousePos) == true) return true;
      }

      return tryRelease(_mousePos);
    }

  private:
    Element *m_parentElement = nullptr;


    virtual void destroy() = 0;

    virtual void update(float _dt) = 0;
    virtual void draw() = 0;

    virtual bool tryPress(const sf::Vector2i _mousePos) noexcept = 0;
    virtual bool tryRelease(const sf::Vector2i _mousePos) noexcept = 0;
  };
}
