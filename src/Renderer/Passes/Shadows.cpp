// #include <Renderer/Passes/Shadows.hpp>
// using namespace Renderer;

// #include <iostream>


// //private
// bool Shadows::s_isEnabled = false;

// GLuint Shadows::s_mapBindStart = 60;
// uint16_t Shadows::s_resolution = 1024;

// GLuint Shadows::s_fbo = 0;
// std::vector<Cubemap> Shadows::s_maps;
// std::shared_ptr<Shader> Shadows::s_shader;
// Camera Shadows::s_camera;

// glm::mat4x4 Shadows::s_curLightProj;
// std::array<glm::mat4x4, 6> Shadows::s_curLightViews;
// GLuint Shadows::s_curLightMapID;
// //private


// void Shadows::init(const std::string &_shadowShaderName) {
//   s_shader = std::make_shared<Shader>(_shadowShaderName);
//   if(s_shader->validate() == false) {
//     std::cout << "[SHADOW ERROR]: failed to load shadow shader, disabling shadows\n";
//     end();
//     return;
//   }

//   s_camera.fov = 90;


//   glCreateFramebuffers(1, &s_fbo);

//   glNamedFramebufferDrawBuffer(s_fbo, GL_NONE);
//   glNamedFramebufferReadBuffer(s_fbo, GL_NONE);

//   s_isEnabled = true;
// }
// void Shadows::end() {
//   s_isEnabled = false;

//   if(s_fbo != 0) {
//     glDeleteFramebuffers(1, &s_fbo);
//     s_fbo = 0;
//   }

//   s_maps.clear();

//   s_shader.reset();
// }

// bool Shadows::begin(const std::vector<Light> &_lights) {
//   if(IsDirty()) {
//     std::cout << "[SHADOW ERROR]: shadows failed to start, disabling shadows\n";
//     return false;
//   }

//   const int lightCount = _lights.size();
//   const int prevLightCount = s_maps.size();

//   s_maps.reserve(lightCount);
//   for(int i = 0; i < lightCount; i++) {
//     if(i >= prevLightCount) {
//       s_maps.emplace_back(s_resolution, GL_DEPTH_COMPONENT24, 1);
//       s_maps.back()();
//     }

//     s_maps[i].bindUnit(s_mapBindStart + i);
//   }

//   if(lightCount <= 0) {
//     std::cout << "[SHADOW ERROR]: No lights to cast shadows with, skipping shadow pass\n";
//     return false;
//   }

//   glBindFramebuffer(GL_FRAMEBUFFER, s_fbo);
//   glViewport(0,0, s_resolution,s_resolution);
//   return true;
// }

// void Shadows::start_light(const Light &_light, size_t _lightIndex) {
//   const glm::vec3 lightPos = _light.transform.position;

//   s_camera.farPlane = _light.radius;
//   s_camera.transform.position = lightPos;
            
//   s_curLightProj = s_camera.getProjectionMatrix(glm::ivec2(s_resolution));
//   s_curLightViews = {
//     glm::lookAt(lightPos, lightPos + glm::vec3{ 1.0f,  0.0f,  0.0f}, glm::vec3{0, -1.0f,  0.0f}), // 0: +X
//     glm::lookAt(lightPos, lightPos + glm::vec3{-1.0f,  0.0f,  0.0f}, glm::vec3{0, -1.0f,  0.0f}), // 1: -X
//     glm::lookAt(lightPos, lightPos + glm::vec3{ 0.0f,  1.0f,  0.0f}, glm::vec3{0,  0.0f,  1.0f}), // 2: +Y
//     glm::lookAt(lightPos, lightPos + glm::vec3{ 0.0f, -1.0f,  0.0f}, glm::vec3{0,  0.0f, -1.0f}), // 3: -Y
//     glm::lookAt(lightPos, lightPos + glm::vec3{ 0.0f,  0.0f,  1.0f}, glm::vec3{0, -1.0f,  0.0f}), // 4: +Z
//     glm::lookAt(lightPos, lightPos + glm::vec3{ 0.0f,  0.0f, -1.0f}, glm::vec3{0, -1.0f,  0.0f})  // 5: -Z
//   };

//   s_curLightMapID = s_maps[_lightIndex].getID();

//   s_shader->use();
//   s_shader->setUniform("uLightPos", lightPos);
//   s_shader->setUniform("uLightRadius", _light.radius);
// }


// void Shadows::SetResolution(uint16_t _resolution) {
//   s_resolution = _resolution;

//   for(Cubemap &shadowMap : s_maps) {
//     shadowMap = Cubemap(_resolution, GL_DEPTH_COMPONENT24, 1);
//     shadowMap();
//   }
// }
