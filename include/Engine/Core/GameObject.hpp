// #pragma once


// namespace Engine {
//   class Component;
//   class Transform;

//   class GameObject {
//   public:
//     GameObject() {
//       m_transform = addComponent<Transform>();
//     }

//     void update() {
//       for(std::shared_ptr<Component> &component : m_components) component->update();
//     }
//     void draw() const {      
//       for(const std::shared_ptr<Component> &component : m_components) component->draw();
//     }


//     std::shared_ptr<Transform> getTransform() noexcept {
//       return m_transform;
//     }

//     template <typename T, typename... Args>
//     std::shared_ptr<T> addComponent(Args&& ..._args) {
//       static_assert(std::is_base_of<Component, T>(), "T must derive from Component class");

//       auto component = std::make_shared<T>(this, std::forward<Args>(_args)...);
//       m_components.push_back(component);
//       return component;
//     }

//   private:
//     std::vector<std::shared_ptr<Component>> m_components;
//     std::shared_ptr<Transform> m_transform;
//   };

//   class Scene {
//   public:
//     std::vector<GameObject> objects;

//     void update() {
//       for(GameObject &object : objects) object.update();
//     }
//     void draw() {
//       for(const GameObject &object : objects) object.draw();
//     }
//   };
// }

// #include <Engine/Core/Component.hpp>