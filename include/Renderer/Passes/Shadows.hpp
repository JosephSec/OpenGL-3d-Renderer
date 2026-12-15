// #pragma once

// #include <string>
// #include <vector>
// #include <array>
// #include <glm/mat4x4.hpp>

// #include <Renderer/API.hpp>

// #include <Renderer/Core/Cubemap.hpp>
// #include <Renderer/Core/Shader.hpp>
// #include <Renderer/Core/MeshRenderer.hpp>
// #include <Renderer/Core/Light.hpp>
// #include <Renderer/Core/Camera.hpp>

// #include <GL/glew.h>


// namespace Renderer {
//   class RENDER3D_API Shadows {
//   public:
//     static void init(const std::string &_shadowShaderName);
//     static void end();

//     static bool begin(const std::vector<Light> &_lights);

//     static void start_light(const Light &_light, size_t _lightIndex);


//     static inline bool IsEnabled() {
//       return s_isEnabled;
//     }
//     static inline bool IsDirty() {
//       return 
//         (s_isEnabled == false) ||
//         (s_fbo == 0) ||
//         (s_resolution <= 0) ||
//         (s_shader.get() == nullptr);
//     }
    

//     static void SetMapBindStart(GLuint _mapBindStart) {
//       s_mapBindStart = _mapBindStart;
//     }
//     static GLuint GetMapBindStart() {
//       return s_mapBindStart;
//     }

//     static void SetResolution(uint16_t _resolution);
//     static inline uint16_t GetResolution() {
//       return s_resolution;
//     }

//     static void SetNearPlane(float _nearPlane) {
//       s_camera.nearPlane = _nearPlane;
//     }
//     static float GetNearPlane() {
//       return s_camera.nearPlane;
//     }


//   // private:
//     static bool s_isEnabled;
    
//     static GLuint s_mapBindStart;
//     static uint16_t s_resolution;
    
//     static GLuint s_fbo;
//     static std::vector<Renderer::Cubemap> s_maps;
//     static std::shared_ptr<Renderer::Shader> s_shader;
//     static Camera s_camera;

//     static glm::mat4x4 s_curLightProj;
//     static std::array<glm::mat4x4, 6> s_curLightViews;
//     static GLuint s_curLightMapID;
//   };
// }