#pragma once
#include <Renderer/Utils/MeshCreator.hpp>
using namespace Renderer;


//before .inl
// static std::vector<Renderer::RenderCommand> renderCommands;
// static std::vector<Renderer::Mesh> meshes;
// static std::map<std::string, Renderer::Shader> shaders;
//before .inl


static void ReserveScene(size_t _n) {
  renderCommands.reserve(_n);
  meshes.reserve(_n);
}
static size_t AddObject(
  Renderer::Mesh _mesh,
  const Renderer::Transform &_t,
  const std::string &_shader,
  GLenum _drawMode = GL_TRIANGLES
) {
  meshes.push_back(std::move(_mesh));
  renderCommands.push_back({&meshes.back(), &shaders[_shader], _t, _drawMode});
  return renderCommands.size() - 1;
}
static void SetColor(const glm::vec4 _color) {
  MeshCreator::SetMeshColor(meshes.back(), _color);
}


static void LoadMeshShowcase() {
  ReserveScene(9);

  //Ground
  AddObject(MeshCreator::Quad(), Transform({0,-1,0}, glm::quat(), {20,1,20}), "Unlit", GL_TRIANGLES);
  SetColor({.05,.05,.05,1});
  //Ground
  
  //3D
  AddObject(MeshCreator::Cube(), Transform({-1.5f,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({1,0,0,1});
  
  AddObject(MeshCreator::Cylinder(), Transform({-1.5f,0,-1.5f}), "Unlit", GL_TRIANGLES);
  SetColor({0,1,0,1});
  //3D
  
  //2D
  AddObject(MeshCreator::Quad(), Transform({0,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({1,0,0,1});
  
  AddObject(MeshCreator::Circle(), Transform({0,0,-1.5f}), "Unlit", GL_TRIANGLES);
  SetColor({0,1,0,1});
  
  AddObject(MeshCreator::Triangle(), Transform({0,0,-3}), "Unlit", GL_TRIANGLES);
  SetColor({0,0,1,1});
  //2D
  
  //Gizmos
  AddObject(MeshCreator::WireCube(), Transform({1.5f,0,0}), "Unlit", GL_LINES);
  SetColor({1,0,0,1});

  AddObject(MeshCreator::WireCircle(), Transform({1.5f,0,-1.5f}), "Unlit", GL_LINES);
  SetColor({0,1,0,1});

  AddObject(MeshCreator::WireSphere(), Transform({1.5f,0,-3}), "Unlit", GL_LINES);
  SetColor({0,0,1,1});
  //Gizmos
}
static void UpdateMeshShowcase(float _dt) {
  static float _t = 0;
  _t += _dt;

  for(size_t i = 1; i < renderCommands.size(); i++) {
    renderCommands[i].transform.rotation = glm::angleAxis(glm::radians(90 * _t), glm::vec3{0,1,0});
  }
}

static void LoadTestScene() {
  // 2 (Sun Core/Shell) + 5 (Planets) + 1 (Moon) + 1 (Saturn Ring) + 5 (Orbits) + 6 (Meteors) + 200 (Stars) = 220
  ReserveScene(220);

  // ==========================================
  // 1. CELESTIAL BODIES & ORBITS (0 - 13)
  // ==========================================
  // 0: Sun (Wire Shell)
  AddObject(MeshCreator::WireSphere(), Transform({0,0,0}, glm::quat(), {3,3,3}), "Unlit", GL_LINES); SetColor({1.0f, 0.6f, 0.0f, 1.0f});
  // 1: Sun Core (Solid Core)
  glm::quat flatRotation = glm::angleAxis(glm::radians(90.0f), glm::vec3{1,0,0});
  AddObject(MeshCreator::Circle(), Transform({0,0,0}, flatRotation, {2.8f, 2.8f, 2.8f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.9f, 0.2f, 1.0f});
  // 2: Mercury
  AddObject(MeshCreator::WireSphere(), Transform({4.5f,0,0}, glm::quat(), glm::vec3(.4f)), "Unlit", GL_LINES); SetColor({0.6f, 0.6f, 0.6f, 1.0f});
  // 3: Venus
  AddObject(MeshCreator::WireSphere(), Transform({6.5f,0,0}, glm::quat(), glm::vec3(.8f)), "Unlit", GL_LINES); SetColor({0.9f, 0.7f, 0.5f, 1.0f});
  // 4: Earth
  AddObject(MeshCreator::WireSphere(), Transform({9.0f,0,0}, glm::quat(), glm::vec3(.9f)), "Unlit", GL_LINES); SetColor({0.2f, 0.5f, 1.0f, 1.0f});
  // 5: Mars
  AddObject(MeshCreator::WireSphere(), Transform({12.0f,0,0}, glm::quat(), glm::vec3(.6f)), "Unlit", GL_LINES); SetColor({1.0f, 0.3f, 0.1f, 1.0f});
  // 6: Moon
  AddObject(MeshCreator::WireSphere(), Transform({10.2f,0,0}, glm::quat(), glm::vec3(.2f)), "Unlit", GL_LINES); SetColor({0.8f, 0.8f, 0.8f, 1.0f});
  // 7: Saturn Body
  AddObject(MeshCreator::WireSphere(), Transform({16.0f,0,0}, glm::quat(), glm::vec3(1.3f)), "Unlit", GL_LINES); SetColor({0.85f, 0.75f, 0.55f, 1.0f});
  // 8: Saturn Ring
  AddObject(MeshCreator::WireCircle(), Transform({16.0f,0,0}, flatRotation, glm::vec3(2.5f)), "Unlit", GL_LINES); SetColor({0.7f, 0.6f, 0.5f, 0.8f});

  // Orbit Track Grids (9 - 13)
  AddObject(MeshCreator::WireCircle(), Transform({0,0,0}, flatRotation, glm::vec3(4.5f)), "Unlit", GL_LINES); SetColor({0.15f,0.15f,0.15f,1});
  AddObject(MeshCreator::WireCircle(), Transform({0,0,0}, flatRotation, glm::vec3(6.5f)), "Unlit", GL_LINES); SetColor({0.15f,0.15f,0.15f,1});
  AddObject(MeshCreator::WireCircle(), Transform({0,0,0}, flatRotation, glm::vec3(9.0f)), "Unlit", GL_LINES); SetColor({0.15f,0.15f,0.15f,1});
  AddObject(MeshCreator::WireCircle(), Transform({0,0,0}, flatRotation, glm::vec3(12.0f)), "Unlit", GL_LINES); SetColor({0.15f,0.15f,0.15f,1});
  AddObject(MeshCreator::WireCircle(), Transform({0,0,0}, flatRotation, glm::vec3(16.0f)), "Unlit", GL_LINES); SetColor({0.15f,0.15f,0.15f,1});

  // ==========================================
  // 2. METEOR SHOWER IN 3D SPACE (14 - 19)
  // ==========================================
  // Distributed across the X, Y, and Z axes so they streak through 3D space, not just across a 2D viewport canvas
  glm::quat meteorDir = glm::angleAxis(glm::radians(-35.0f), glm::vec3{0, 0, 1}); 
  AddObject(MeshCreator::Triangle(), Transform({-15.0f, 8.0f, -5.0f},  meteorDir, {0.1f, 1.2f, 0.1f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.5f, 0.2f, 0.8f});
  AddObject(MeshCreator::Triangle(), Transform({-12.0f, 11.0f, 8.0f},  meteorDir, {0.08f, 0.9f, 0.08f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.8f, 0.4f, 0.6f});
  AddObject(MeshCreator::Triangle(), Transform({-18.0f, 9.0f, -12.0f}, meteorDir, {0.12f, 1.5f, 0.12f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.4f, 0.3f, 0.7f});
  AddObject(MeshCreator::Triangle(), Transform({-5.0f,  14.0f, 4.0f},   meteorDir, {0.07f, 0.8f, 0.07f}), "Unlit", GL_TRIANGLES); SetColor({0.5f, 0.8f, 1.0f, 0.5f});
  AddObject(MeshCreator::Triangle(), Transform({-22.0f, 6.0f,  15.0f},  meteorDir, {0.15f, 1.8f, 0.15f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.6f, 0.2f, 0.9f});
  AddObject(MeshCreator::Triangle(), Transform({-9.0f,  12.0f, -2.0f},  meteorDir, {0.1f,  1.1f, 0.1f}), "Unlit", GL_TRIANGLES); SetColor({1.0f, 0.9f, 0.6f, 0.8f});

  // ==========================================
  // 3. PROCEDURAL 3D STARFIELD GENERATOR (20 - 219)
  // ==========================================
  // Seeds the random generator to keep star positions consistent on every load execution
  srand(42); 

  for (int i = 0; i < 200; i++) {
    // Generate a random vector direction using standard spherical coordinates
    float theta = (rand() % 360) * 3.14159f / 180.f;
    float phi = (rand() % 180) * 3.14159f / 180.f;
    
    // Position stars in a massive 3D shell radius outside the solar system (distance between 40 and 70 units away)
    float radius = 40.0f + (rand() % 300 / 10.0f); 

    glm::vec3 starPosition;
    starPosition.x = radius * sin(phi) * cos(theta);
    starPosition.y = radius * cos(phi);
    starPosition.z = radius * sin(phi) * sin(theta);

    // Randomize star sizing slightly to generate depth perception
    float starScale = 0.05f + (rand() % 10 / 100.0f);

    // Give some stars subtle tint variations (pure white, soft blue-white, pale yellow-white)
    float blueTint = 0.8f + (rand() % 20 / 100.0f);
    float redTint  = 0.8f + (rand() % 20 / 100.0f);

    // Alternate primitive structures between Quads and Triangles for geometric texturing
    if (i % 2 == 0) {
      AddObject(MeshCreator::Quad(), Transform(starPosition, glm::quat(), glm::vec3(starScale)), "Unlit", GL_TRIANGLES);
    } else {
      AddObject(MeshCreator::Triangle(), Transform(starPosition, glm::quat(), glm::vec3(starScale)), "Unlit", GL_TRIANGLES);
    }

    SetColor({redTint, blueTint, 1.0f, 0.4f + (rand() % 5 / 10.0f)}); // Varied transparency creates twinkle depth
  }
}
static void UpdateTestScene(float _dt) {
  static float _t = 0;
  _t += _dt;

  if (renderCommands.size() < 220) return;

  // Rotational Transformation Anchors
  glm::quat universalSpin = glm::angleAxis(glm::radians(90.0f * _t), glm::vec3{0, 1, 0});
  glm::quat earthTilt     = glm::angleAxis(glm::radians(23.5f), glm::vec3{0, 0, 1});
  glm::quat marsTilt      = glm::angleAxis(glm::radians(25.0f), glm::vec3{0, 0, 1});
  glm::quat saturnTilt    = glm::angleAxis(glm::radians(26.7f), glm::vec3{1, 0, 1});
  glm::quat flatRotation  = glm::angleAxis(glm::radians(90.0f), glm::vec3{1, 0, 0});

  // 0 & 1: Sun System Setup
  renderCommands[0].transform.rotation = universalSpin;
  renderCommands[1].transform.rotation = flatRotation * universalSpin;

  // 2: Mercury Orbit
  float mercuryAngle = _t * 2.0f; 
  renderCommands[2].transform.position = glm::vec3(glm::cos(mercuryAngle) * 4.5f, 0.0f, glm::sin(mercuryAngle) * 4.5f);
  renderCommands[2].transform.rotation = universalSpin;

  // 3: Venus Orbit
  float venusAngle = _t * 1.5f;
  renderCommands[3].transform.position = glm::vec3(glm::cos(venusAngle) * 6.5f, 0.0f, glm::sin(venusAngle) * 6.5f);
  renderCommands[3].transform.rotation = universalSpin;

  // 4: Earth Orbit (Tilted)
  float earthAngle = _t * 1.0f;
  glm::vec3 earthPos = glm::vec3(glm::cos(earthAngle) * 9.0f, 0.0f, glm::sin(earthAngle) * 9.0f);
  renderCommands[4].transform.position = earthPos;
  renderCommands[4].transform.rotation = earthTilt * universalSpin;

  // 5: Mars Orbit (Tilted)
  float marsAngle = _t * 0.8f;
  renderCommands[5].transform.position = glm::vec3(glm::cos(marsAngle) * 12.0f, 0.0f, glm::sin(marsAngle) * 12.0f);
  renderCommands[5].transform.rotation = marsTilt * universalSpin;

  // 6: Moon Orbiting Earth
  float moonAngle = _t * 5.0f;
  float moonRadius = 1.3f;
  renderCommands[6].transform.position = earthPos + glm::vec3(glm::cos(moonAngle) * moonRadius, 0.0f, glm::sin(moonAngle) * moonRadius);
  renderCommands[6].transform.rotation = universalSpin;

  // 7: Saturn Body
  float saturnAngle = _t * 0.5f;
  glm::vec3 saturnPos = glm::vec3(glm::cos(saturnAngle) * 16.0f, 0.0f, glm::sin(saturnAngle) * 16.0f);
  renderCommands[7].transform.position = saturnPos;
  renderCommands[7].transform.rotation = saturnTilt * universalSpin;

  // 8: Saturn Flat Ring System
  renderCommands[8].transform.position = saturnPos;
  renderCommands[8].transform.rotation = saturnTilt * flatRotation;

  // (Indices 9 to 13 are tracking orbits, static grid lines do not transform)

  // ==========================================
  // 3D METEOR STREAM UPDATE SYSTEM (14 - 19)
  // ==========================================
  // Velocity spreads down diagonally through three dimensions
  glm::vec3 meteorVelocity = glm::vec3(-12.0f, -8.4f, 4.0f); 

  for (size_t i = 14; i <= 19; i++) {
    renderCommands[i].transform.position += meteorVelocity * _dt;

    // Boundary wrapping: If a meteor sinks below our horizon threshold plane, reset it high into the 3D sky dome
    if (renderCommands[i].transform.position.y < -10.0f) {
       float dispersionOffset = (i - 14) * 4.0f;
       renderCommands[i].transform.position = glm::vec3(-5.0f + dispersionOffset, 18.0f, -15.0f + (dispersionOffset * 1.5f));
    }
  }

  // (Indices 20 to 219 are distant stars—they remain completely static in the deep universe background environment)
}
