// #pragma once

// #include <Renderer/Core/Transform.hpp>
// #include <Renderer/Core/MeshRenderer.hpp>
// #include <Engine/Core/GameObject.hpp>


// namespace Engine {
//   class Component {
//   public:
//     explicit Component(GameObject *_gameObject = nullptr) : m_gameObject(_gameObject) {}
//     virtual ~Component() {}

//     virtual void update() {}
//     virtual void draw() const {}

//     std::shared_ptr<GameObject> getGameObject() noexcept {
//       return m_gameObject;
//     }
//     std::shared_ptr<Transform> getTransform() noexcept {
//       return m_gameObject->getTransform();
//     }

//   protected:
//     std::shared_ptr<GameObject> m_gameObject;
//   };
//   struct Transform : public Component, public Renderer::Transform {
//   public:
//     Transform(
//       GameObject *_gameObject = nullptr,
//       const glm::vec3 _pos = glm::vec3(0),
//       const glm::quat _rotation = glm::quat(),
//       const glm::vec3 _scale = glm::vec3(1)
//     ) : Component(_gameObject), Renderer::Transform(_pos, _rotation, _scale) {}
//     Transform(
//       GameObject *_gameObject,
//       const glm::mat4 &_model
//     ) : Component(_gameObject), Renderer::Transform(_model) {}
//   };
// }