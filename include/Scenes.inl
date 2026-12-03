#pragma once
#include <Renderer/Utils/MeshCreator.hpp>

#include <random>
#include <chrono>


//before .inl
// static std::vector<Renderer::Mesh> meshes;
// static std::map<std::string, Renderer::Shader> shaders;
// static std::map<std::string, Renderer::Texture> textures;
// static std::vector<Renderer::RenderCommand> renderCommands;
// static std::vector<Renderer::Lights> lights;

// static Renderer::Camera *camera = nullptr;                                                                           
// static Renderer::Skybox skybox;
// static std::vector<glm::vec3> areas;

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
  renderCommands.push_back({&meshes.back(), &shaders[_shader], nullptr, nullptr, _t, _drawMode});
  return renderCommands.size() - 1;
}
static void SetColor(const glm::vec4 _color) {
  Renderer::MeshCreator::SetMeshColor(meshes.back(), _color);
}
static void SetAlbedoTex(const std::string &_texture) {
  Renderer::Texture *texPtr = (_texture == "None")? nullptr : &textures[_texture];
  renderCommands.back().albedoTex = texPtr;
}
static void SetNormalTex(const std::string &_texture) {
  Renderer::Texture *texPtr = (_texture == "None")? nullptr : &textures[_texture];
  renderCommands.back().normalTex = texPtr;
}
static void SetCullBackFace(bool _doCulling) {
  renderCommands.back().cullBackFace = _doCulling;
}


static void LoadMeshShowcase() {
  //Grounds | 3D | 2D | Gizmos | Test | Total
  //2       | 3  | 3  | 3      | 2    | 13
  
  ReserveScene(13);

  lights = {
    Renderer::Light(areas[0] + glm::vec3{-1.5f,1, 1.5f}, glm::vec4{1,1,1,1}),
    Renderer::Light(areas[0] + glm::vec3{-1.5f,1,-1.5f}, glm::vec4{1,1,1,1}),
    Renderer::Light(areas[0] + glm::vec3{ 1.5f,1,-1.5f}, glm::vec4{1,1,1,1}),
    Renderer::Light(areas[0] + glm::vec3{ 1.5f,1, 1.5f}, glm::vec4{1,1,1,1}),

    Renderer::Light(areas[1] + glm::vec3{0,1,0}, glm::vec4{1,0,0,1}),
    Renderer::Light(areas[1] + glm::vec3{0,1,0}, glm::vec4{0,1,0,1}),
    Renderer::Light(areas[1] + glm::vec3{0,1,0}, glm::vec4{0,0,1,1}),
    Renderer::Light(areas[1] + glm::vec3{0,1,0}, glm::vec4{1,1,1,1}),
  };
  for(Renderer::Light &light : lights) light.radius = 10;

  
  textures.insert({
    "Dirt-Block",
    Renderer::Texture(System::PATH+"/assets/textures/dirt_block.png")
  });


  { //Grounds (2)
    AddObject(Renderer::MeshCreator::Quad(), Renderer::Transform(areas[0] + glm::vec3{0,-1,0}, glm::quat(), {5,1,5}), "Lit", GL_TRIANGLES);
    SetColor({0,0,0,1});
    
    AddObject(Renderer::MeshCreator::Quad(), Renderer::Transform(areas[1] + glm::vec3{0,-1,0}, glm::quat(), {5,1,5}), "Lit", GL_TRIANGLES);
    SetColor({.25f,.18f,.12f, 1});
  } //Grounds (2)

  { //3D (3)
    AddObject(Renderer::MeshCreator::Cube(), Renderer::Transform(areas[0] + glm::vec3{-1.5f,0,1.5f}), "Lit", GL_TRIANGLES);
    SetColor({1,0,0,1});
    SetAlbedoTex("Dirt-Block");

    AddObject(Renderer::MeshCreator::Cylinder(), Renderer::Transform(areas[0] + glm::vec3{-1.5f,0,0}), "Lit", GL_TRIANGLES);
    SetColor({0,1,0,1});
    
    AddObject(Renderer::MeshCreator::UVSphere(), Renderer::Transform(areas[0] + glm::vec3{-1.5f,0,-1.5f}), "Lit", GL_TRIANGLES);
    SetColor({0,0,1,1});
  } //3D (3)
  { //2D (3)
    AddObject(Renderer::MeshCreator::Quad(), Renderer::Transform(areas[0] + glm::vec3{0,0,1.5f}), "Unlit", GL_TRIANGLES);
    SetColor({1,0,0,1});
    
    AddObject(Renderer::MeshCreator::Circle(), Renderer::Transform(areas[0] + glm::vec3{0,0,0}), "Unlit", GL_TRIANGLES);
    SetColor({0,1,0,1});
    
    AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform(areas[0] + glm::vec3{0,0,-1.5f}), "Unlit", GL_TRIANGLES);
    SetColor({0,0,1,1});
  } //2D (3)
  { //Gizmos (3)
    AddObject(Renderer::MeshCreator::WireCube(), Renderer::Transform(areas[0] + glm::vec3{1.5f,0,1.5f}), "Unlit", GL_LINES);
    SetColor({1,0,0,1});

    AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform(areas[0] + glm::vec3{1.5f,0,0}), "Unlit", GL_LINES);
    SetColor({0,1,0,1});

    AddObject(Renderer::MeshCreator::WireSphere(), Renderer::Transform(areas[0] + glm::vec3{1.5f,0,-1.5f}), "Unlit", GL_LINES);
    SetColor({0,0,1,1});
  } //Gizmos (3)

  { //Test (2)
    Renderer::Mesh blade; {
      blade();

      static constexpr uint8_t segments  = 4;
      static constexpr float   scale     = 0.1f;
      static constexpr float   width     = 0.2f;
      static constexpr float   halfWidth = width / 2.0f;

      std::vector<Renderer::Mesh::Vertex> vertices;

      vertices.push_back(Renderer::Mesh::Vertex{{0.f, scale, 0.f}, {1,1,1,1}, {0,0}, {0,0,1}});

      for(int i = 1; i <= segments; i++) {
        const float t     = static_cast<float>(i) / static_cast<float>(segments);
        const float h     = scale * (1.0f - t);        // height: scale → 0
        const float w     = halfWidth * scale * t;     // taper: 0 at tip → full at base
        const float curve = t * t * scale * 0.4f;      // subtle forward lean
        
        const float ny = 0.8f * t;
        const float nz = 1.0f;
        const float invLen = 1.0f / std::sqrt(ny * ny + nz * nz);
        
        const glm::vec3 normal{0.0f, ny * invLen, nz * invLen};

        vertices.push_back(Renderer::Mesh::Vertex{{ w, h, curve}, {1,1,1,1}, {0,0}, normal});
        vertices.push_back(Renderer::Mesh::Vertex{{-w, h, curve}, {1,1,1,1}, {0,0}, normal});
      }

      blade.setVertices(vertices);

      std::vector<Renderer::Mesh::Index> indices;
      indices.insert(indices.end(), {0u, 1u, 2u});
      for(int i = 1; i < segments; i++) {
        const Renderer::Mesh::Index r1l = 2 * i - 1;
        const Renderer::Mesh::Index r1r = 2 * i;
        const Renderer::Mesh::Index r2l = 2 * i + 1;
        const Renderer::Mesh::Index r2r = 2 * i + 2;
        indices.insert(indices.end(), {r1r, r1l, r2l,  r1r, r2l, r2r});
      }
      blade.setIndices(indices);

      // Random scatter
      static constexpr glm::vec2 area     = glm::vec2{5, 5};
      static constexpr int       density  = 50;
      static const     glm::vec3 position = areas[1] + glm::vec3{0,-1,0};

      const int count = static_cast<int>(area.x * density * area.y * density);

      std::mt19937 rng(42); // change seed for a different field layout
      std::uniform_real_distribution<float> distX    (-area.x * 0.5f, area.x * 0.5f);
      std::uniform_real_distribution<float> distZ    (-area.y * 0.5f, area.y * 0.5f);
      std::uniform_real_distribution<float> distAngle(0.f, glm::two_pi<float>());

      std::vector<glm::mat4> instances;
      instances.reserve(count);

      for(int i = 0; i < count; i++) {
          instances.push_back(Renderer::Transform(
              position + glm::vec3{distX(rng), 0.f, distZ(rng)},
              glm::angleAxis(distAngle(rng), glm::vec3{0, 1, 0})
          ).getModelMatrix());
      }

      blade.setInstances(instances);
    }
    AddObject(std::move(blade), Renderer::Transform(areas[1] + glm::vec3{0,0,0}), "Grass", GL_TRIANGLES);
    SetCullBackFace(false);
    SetColor({0.475f, 0.753f, 0.353f,1});

    
    AddObject(Renderer::MeshCreator::Cube(), Renderer::Transform(areas[1] + glm::vec3{0,-.5f,0}), "Lit", GL_TRIANGLES);
    SetAlbedoTex("Dirt-Block");
  } //Test (2)
}
static void UpdateMeshShowcase(float _dt) {
  static float t = 0;
  t += _dt;
  
  shaders["Grass"].use();
  shaders["Grass"].setUniform("uT", t);

  const float angle = glm::radians(90 * t);
  const glm::vec3 axis = glm::vec3{0,1,0};
  for(size_t i = 2; i < renderCommands.size() - 1; i++) {
    renderCommands[i].transform.rotation = glm::angleAxis(angle, axis);
  }

  for(int i = 4; i < lights.size(); i++) {
    float lightT = t + glm::two_pi<float>() * (i - 4) / 4.0f;

    lights[i].transform.position = areas[1] + glm::vec3{glm::cos(lightT) * 1.5f, 1, -glm::sin(lightT) * 1.5f};
  }
}

static void LoadSpaceScene() {
  static constexpr unsigned int RES_A = 40;
  static constexpr unsigned int RES_B = 30;
  static constexpr unsigned int RES_C = 20;


  { //Load Textures
    textures.insert({
      "Earth-Day",
      Renderer::Texture(System::PATH+"/assets/textures/space/earth/day.jpg")
    });
    textures.insert({
      "Earth-Normal",
      Renderer::Texture(System::PATH+"/assets/textures/space/earth/normal.jpg")
    });
    textures.insert({
      "Earth-Moon",
      Renderer::Texture(System::PATH+"/assets/textures/space/moon.jpg")
    });
    textures.insert({
      "Sun",
      Renderer::Texture(System::PATH+"/assets/textures/space/sun.jpg")
    });
    textures.insert({
      "Mercury",
      Renderer::Texture(System::PATH+"/assets/textures/space/mercury.jpg")
    });
    textures.insert({
      "Mercury",
      Renderer::Texture(System::PATH+"/assets/textures/space/mercury.jpg")
    });
    textures.insert({
      "Mars",
      Renderer::Texture(System::PATH+"/assets/textures/space/mars.jpg")
    });
    textures.insert({
      "Jupiter",
      Renderer::Texture(System::PATH+"/assets/textures/space/jupiter.jpg")
    });
    textures.insert({
      "Saturn",
      Renderer::Texture(System::PATH+"/assets/textures/space/saturn.jpg")
    });
  } //Load Textures


  // Object breakdown:
  // 1   Sun UVSphere (pulsing)
  // 6   Planets: Mercury/Venus/Earth/Mars/Jupiter/Saturn (UVSphere)
  // 5   Saturn rings gradient (WireCircle × 5)
  // 4   Moons: Luna/Phobos/Deimos/Titan (UVSphere)
  //remove // 3   Atmospheric halos: Earth/Jupiter/Saturn (WireCircle, billboarded)
  // 6   Orbit tracks (WireCircle × 6)
  // 1   Comet (Triangle, elliptical path)
  // 6   Meteors (Triangle × 6)
  // 400 Asteroid belt (Triangle × 400)
  // 200 Stars — spectral color classes (billboarded Quad/Triangle × 200)
  // TOTAL = 632
  ReserveScene(632);

  glm::quat flatRotation = glm::angleAxis(glm::radians(90.0f), glm::vec3{1,0,0});

  // ============================================================
  // 0. SUN — solid UVSphere (scale pulses in UpdateTestScene)
  // ============================================================
  AddObject(Renderer::MeshCreator::UVSphere(2.8f, RES_A, RES_A), Renderer::Transform({0,0,0}), "Unlit", GL_TRIANGLES);
  SetAlbedoTex("Sun");
  SetColor({1,1,1,1});

  // ============================================================
  // 1-6. PLANETS — UVSphere
  // ============================================================
  // 1: Mercury — gray, 4.5u
  AddObject(Renderer::MeshCreator::UVSphere(0.35f, RES_B, RES_B), Renderer::Transform({4.5f,0,0}), "Unlit", GL_TRIANGLES);
  SetAlbedoTex("Mercury");
  SetColor({1,1,1,1});
  // 2: Venus — pale yellow-orange, 6.5u
  AddObject(Renderer::MeshCreator::UVSphere(0.75f, RES_B, RES_B), Renderer::Transform({6.5f,0,0}), "Unlit", GL_TRIANGLES);
  SetAlbedoTex("Venus");
  SetColor({1,1,1,1});
  // 3: Earth — blue-white, 9.0u
  AddObject(Renderer::MeshCreator::UVSphere(0.85f, RES_B, RES_B), Renderer::Transform({9.0f,0,0}), "Unlit", GL_TRIANGLES);
  SetAlbedoTex("Earth-Day");
  SetNormalTex("Earth-Normal");
  SetColor({1,1,1,1});
  // 4: Mars — rust-red, 12.0u
  AddObject(Renderer::MeshCreator::UVSphere(0.50f, RES_B, RES_B), Renderer::Transform({12.0f,0,0}), "Unlit",GL_TRIANGLES);
  SetAlbedoTex( "Mars");
  SetColor({1,1,1,1});
  // 5: Jupiter — warm tan, 18.0u
  AddObject(Renderer::MeshCreator::UVSphere(2.00f, RES_B, RES_B), Renderer::Transform({18.0f,0,0}), "Unlit",GL_TRIANGLES);
  SetAlbedoTex( "Jupiter");
  SetColor({1,1,1,1});
  // 6: Saturn — golden, 25.0u
  AddObject(Renderer::MeshCreator::UVSphere(1.60f, RES_B, RES_B), Renderer::Transform({25.0f,0,0}), "Unlit",GL_TRIANGLES);
  SetAlbedoTex( "Saturn");
  SetColor({1,1,1,1});

  // ============================================================
  // 7-11. SATURN RINGS — 5-layer gradient (innermost → outermost)
  // Alpha falls off outward to fake Cassini Division density drop
  // ============================================================
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(4.0f)), "Unlit", GL_LINES); SetColor({0.90f,0.82f,0.60f,0.85f});
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(4.8f)), "Unlit", GL_LINES); SetColor({0.85f,0.75f,0.55f,0.70f});
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(5.6f)), "Unlit", GL_LINES); SetColor({0.78f,0.68f,0.48f,0.45f}); // Cassini-ish gap
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(6.4f)), "Unlit", GL_LINES); SetColor({0.75f,0.65f,0.45f,0.30f});
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(7.6f)), "Unlit", GL_LINES); SetColor({0.70f,0.60f,0.40f,0.12f}); // faint outer

  // ============================================================
  // 12-15. MOONS — UVSphere
  // ============================================================
  // 12: Luna (Earth's moon)
  AddObject(Renderer::MeshCreator::UVSphere(0.22f, RES_C, RES_C), Renderer::Transform({10.3f,0,0}), "Unlit", GL_TRIANGLES);
  SetAlbedoTex("Earth-Moon");
  SetColor({1,1,1,1});
  // 13: Phobos (Mars inner moon — fast)
  AddObject(Renderer::MeshCreator::UVSphere(0.08f, RES_C, RES_C), Renderer::Transform({12.6f,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({0.55f, 0.38f, 0.30f, 1.0f});
  // 14: Deimos (Mars outer moon — slower)
  AddObject(Renderer::MeshCreator::UVSphere(0.06f, RES_C, RES_C), Renderer::Transform({12.95f,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({0.50f, 0.35f, 0.28f, 1.0f});
  // 15: Titan (Saturn's large moon — hazy orange)
  AddObject(Renderer::MeshCreator::UVSphere(0.30f, RES_C, RES_C), Renderer::Transform({27.5f,0,0}), "Unlit", GL_TRIANGLES);
  SetColor({0.90f, 0.68f, 0.35f, 1.0f});

  // ============================================================
  // 16-18. ATMOSPHERIC HALOS — WireCircle, billboarded in Update
  // Follow their planet and face the camera each frame
  // ============================================================
  // 16: Earth halo — faint blue
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({9.0f,0,0}, flatRotation, glm::vec3(2.4f)), "Unlit", GL_LINES);
  SetColor({0.30f, 0.55f, 1.0f, 0.09f});
  // 17: Jupiter halo — faint tan
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({18.0f,0,0}, flatRotation, glm::vec3(5.5f)), "Unlit", GL_LINES);
  SetColor({0.90f, 0.72f, 0.50f, 0.07f});
  // 18: Saturn halo — faint gold, wide
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({25.0f,0,0}, flatRotation, glm::vec3(8.5f)), "Unlit", GL_LINES);
  SetColor({0.88f, 0.78f, 0.52f, 0.06f});

  // ============================================================
  // 19-24. ORBIT TRACKS — static, no Update needed
  // ============================================================
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3( 4.5f)), "Unlit", GL_LINES); SetColor({0.12f,0.12f,0.12f,1.0f}); // Mercury
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3( 6.5f)), "Unlit", GL_LINES); SetColor({0.12f,0.12f,0.12f,1.0f}); // Venus
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3( 9.0f)), "Unlit", GL_LINES); SetColor({0.14f,0.17f,0.26f,1.0f}); // Earth (subtle blue)
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3(12.0f)), "Unlit", GL_LINES); SetColor({0.12f,0.12f,0.12f,1.0f}); // Mars
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3(18.0f)), "Unlit", GL_LINES); SetColor({0.12f,0.12f,0.12f,1.0f}); // Jupiter
  AddObject(Renderer::MeshCreator::WireCircle(), Renderer::Transform({0,0,0}, flatRotation, glm::vec3(25.0f)), "Unlit", GL_LINES); SetColor({0.12f,0.12f,0.12f,1.0f}); // Saturn

  // ============================================================
  // 25. COMET — elongated Triangle, icy blue-white
  // Orbits on a wide ellipse (semi-major 22, semi-minor 10)
  // Update rotates tail to point away from sun
  // ============================================================
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({22.0f,2.0f,0.0f}, glm::quat(), {0.12f,2.8f,0.12f}), "Unlit", GL_TRIANGLES);
  SetColor({0.85f, 0.95f, 1.0f, 0.90f});

  // ============================================================
  // 26-31. METEOR SHOWER — 6 Triangles
  // ============================================================
  glm::quat meteorTilt = glm::angleAxis(glm::radians(-40.0f), glm::vec3{0,0,1});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({-18.0f, 9.0f,  -6.0f}, meteorTilt, {0.10f,1.3f,0.10f}), "Unlit", GL_TRIANGLES); SetColor({1.0f,0.55f,0.2f,0.85f});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({-14.0f,12.0f,   9.0f}, meteorTilt, {0.08f,1.0f,0.08f}), "Unlit", GL_TRIANGLES); SetColor({1.0f,0.80f,0.4f,0.65f});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({-20.0f,10.0f, -13.0f}, meteorTilt, {0.12f,1.6f,0.12f}), "Unlit", GL_TRIANGLES); SetColor({1.0f,0.42f,0.3f,0.75f});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({ -6.0f,15.0f,   5.0f}, meteorTilt, {0.07f,0.9f,0.07f}), "Unlit", GL_TRIANGLES); SetColor({0.6f,0.85f,1.0f,0.55f});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({-25.0f, 7.0f,  16.0f}, meteorTilt, {0.15f,1.9f,0.15f}), "Unlit", GL_TRIANGLES); SetColor({1.0f,0.60f,0.2f,0.90f});
  AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform({-10.0f,13.0f,  -3.0f}, meteorTilt, {0.10f,1.2f,0.10f}), "Unlit", GL_TRIANGLES); SetColor({1.0f,0.90f,0.6f,0.80f});

  // ============================================================
  // 32-431. ASTEROID BELT — 400 tiny Triangles
  // Torus band: 13.5 → 16.5 units (between Mars 12.0 and Jupiter 18.0)
  // Update drives each asteroid's individual orbital motion
  // ============================================================
  srand(99);
  for (int i = 0; i < 400; i++) {
    float radius = 13.5f + (rand() % 300) / 100.0f;
    float angle  = (rand() % 628) / 100.0f;
    float y      = ((rand() % 100) - 50) / 100.0f;
    float scale  = 0.03f + (rand() % 6) / 100.0f;

    glm::vec3 pos = {radius * glm::cos(angle), y, radius * glm::sin(angle)};

    float r = 0.45f + (rand() % 20) / 100.0f;
    float g = 0.38f + (rand() % 15) / 100.0f;
    float b = 0.30f + (rand() % 10) / 100.0f;

    AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform(pos, glm::quat(), glm::vec3(scale)), "Unlit", GL_TRIANGLES);
    SetColor({r, g, b, 1.0f});
  }

  // ============================================================
  // 432-631. STARFIELD — 200 billboarded Quad/Triangle
  // 5 spectral classes: O/B blue-white, A white, F/G yellow-white,
  //                     K orange, M red — roughly matching real ratios
  // ============================================================
  srand(42);
  for (int i = 0; i < 200; i++) {
    float theta  = (rand() % 360) * glm::pi<float>() / 180.0f;
    float phi    = (rand() % 180) * glm::pi<float>() / 180.0f;
    float radius = 50.0f + (rand() % 400) / 10.0f;

    glm::vec3 pos = {
      radius * glm::sin(phi) * glm::cos(theta),
      radius * glm::cos(phi),
      radius * glm::sin(phi) * glm::sin(theta)
    };

    float scale = 0.04f + (rand() % 12) / 100.0f;
    float alpha = 0.35f + (rand() % 6)  / 10.0f;

    // Spectral class by index — repeats in a 10-cycle pattern
    glm::vec4 starColor;
    int cls = i % 10;
    if      (cls < 2) starColor = {0.70f, 0.80f, 1.00f, alpha}; // O/B: hot blue-white (20%)
    else if (cls < 5) starColor = {0.90f, 0.92f, 1.00f, alpha}; // A:   white-blue (30%)
    else if (cls < 8) starColor = {1.00f, 0.95f, 0.70f, alpha}; // F/G: yellow-white (30%)
    else if (cls < 9) starColor = {1.00f, 0.60f, 0.30f, alpha}; // K:   orange (10%)
    else              starColor = {1.00f, 0.30f, 0.20f, alpha}; // M:   red (10%)

    if (i % 2 == 0)
      AddObject(Renderer::MeshCreator::Quad(),     Renderer::Transform(pos, glm::quat(), glm::vec3(scale)), "Unlit", GL_TRIANGLES);
    else
      AddObject(Renderer::MeshCreator::Triangle(), Renderer::Transform(pos, glm::quat(), glm::vec3(scale)), "Unlit", GL_TRIANGLES);

    SetColor(starColor);
  }
}
static void UpdateSpaceScene(float _dt) {
  static float t = 0;
  t += _dt;

  if (renderCommands.size() < 632) return;

  // ============================================================
  // ORBITAL SPEEDS — relative to Earth = 1.0 (365-day baseline)
  // ============================================================
  const float mercurySpeed = 4.15f;
  const float venusSpeed   = 1.62f;
  const float earthSpeed   = 1.00f;
  const float marsSpeed    = 0.53f;
  const float jupiterSpeed = 0.084f;
  const float saturnSpeed  = 0.034f;
  const float lunaSpeed    = 10.0f;
  const float phobosSpeed  = 25.0f;
  const float deimosSpeed  = 12.0f;
  const float titanSpeed   =  4.5f;
  const float cometSpeed   =  0.08f;

  glm::quat flatRotation = glm::angleAxis(glm::radians(90.0f),  glm::vec3{1,0,0});
  glm::quat selfSpin     = glm::angleAxis(glm::radians(45.0f * t), glm::vec3{0,1,0});
  glm::quat sunSpin      = glm::angleAxis(glm::radians( 8.0f * t), glm::vec3{0,1,0});
  glm::quat earthTilt    = glm::angleAxis(glm::radians(23.5f),  glm::vec3{0,0,1});
  glm::quat marsTilt     = glm::angleAxis(glm::radians(25.2f),  glm::vec3{0,0,1});
  glm::quat jupiterTilt  = glm::angleAxis(glm::radians( 3.1f),  glm::vec3{0,0,1});
  glm::quat saturnTilt   = glm::angleAxis(glm::radians(26.7f),  glm::vec3{0,0,1});

  auto orbitPos = [](float angle, float radius, float inclineDeg) -> glm::vec3 {
    float inc = glm::radians(inclineDeg);
    return {radius * glm::cos(angle),
            radius * glm::sin(angle) * glm::sin(inc),
            radius * glm::sin(angle) * glm::cos(inc)};
  };

  // ============================================================
  // 0. SUN — slow spin + subtle breathing pulse
  // ============================================================
  float sunPulse = 1.0f + 0.015f * glm::sin(t * 0.35f);
  renderCommands[0].transform.rotation = sunSpin;
  renderCommands[0].transform.scale    = glm::vec3(sunPulse);

  // ============================================================
  // 1-6. PLANETS
  // ============================================================
  glm::vec3 mercuryPos = orbitPos(t * mercurySpeed,  4.5f, 7.0f);
  renderCommands[1].transform.position = mercuryPos;
  renderCommands[1].transform.rotation = selfSpin;

  glm::vec3 venusPos = orbitPos(t * venusSpeed, 6.5f, 3.4f);
  renderCommands[2].transform.position = venusPos;
  renderCommands[2].transform.rotation = selfSpin;

  glm::vec3 earthPos = orbitPos(t * earthSpeed, 9.0f, 1.0f);
  renderCommands[3].transform.position = earthPos;
  renderCommands[3].transform.rotation = earthTilt * selfSpin;

  glm::vec3 marsPos = orbitPos(t * marsSpeed, 12.0f, 1.85f);
  renderCommands[4].transform.position = marsPos;
  renderCommands[4].transform.rotation = marsTilt * selfSpin;

  glm::vec3 jupiterPos = orbitPos(t * jupiterSpeed, 18.0f, 1.3f);
  renderCommands[5].transform.position = jupiterPos;
  renderCommands[5].transform.rotation = jupiterTilt * selfSpin;

  glm::vec3 saturnPos = orbitPos(t * saturnSpeed, 25.0f, 2.5f);
  renderCommands[6].transform.position = saturnPos;
  renderCommands[6].transform.rotation = saturnTilt * selfSpin;

  // ============================================================
  // 7-11. SATURN RINGS — follow Saturn's position + tilt
  // ============================================================
  for (size_t i = 7; i <= 11; i++) {
    renderCommands[i].transform.position = saturnPos;
    renderCommands[i].transform.rotation = saturnTilt * flatRotation;
  }

  // ============================================================
  // 12-15. MOONS
  // ============================================================
  // 12: Luna
  float lunaAngle = t * lunaSpeed;
  renderCommands[12].transform.position = earthPos +
    glm::vec3(glm::cos(lunaAngle) * 1.4f, 0.0f, glm::sin(lunaAngle) * 1.4f);
  renderCommands[12].transform.rotation = selfSpin;

  // 13: Phobos (fast inner Mars moon)
  float phobosAngle = t * phobosSpeed;
  renderCommands[13].transform.position = marsPos +
    glm::vec3(glm::cos(phobosAngle) * 0.65f, 0.0f, glm::sin(phobosAngle) * 0.65f);
  renderCommands[13].transform.rotation = selfSpin;

  // 14: Deimos (slower outer Mars moon)
  float deimosAngle = t * deimosSpeed;
  renderCommands[14].transform.position = marsPos +
    glm::vec3(glm::cos(deimosAngle) * 1.0f, 0.05f, glm::sin(deimosAngle) * 1.0f);
  renderCommands[14].transform.rotation = selfSpin;

  // 15: Titan
  float titanAngle = t * titanSpeed;
  renderCommands[15].transform.position = saturnPos +
    glm::vec3(glm::cos(titanAngle) * 2.8f, 0.0f, glm::sin(titanAngle) * 2.8f);
  renderCommands[15].transform.rotation = selfSpin;

  // ============================================================
  // 25. COMET — parametric ellipse (semi-major 22, semi-minor 10)
  // Tail (triangle long axis = +Y) points away from sun each frame
  // ============================================================
  float cometAngle       = t * cometSpeed;
  glm::vec3 cometPos     = {22.0f * glm::cos(cometAngle),
                             3.0f * glm::sin(cometAngle * 0.5f),
                            10.0f * glm::sin(cometAngle)};
  renderCommands[25].transform.position = cometPos;
  {
    const glm::vec3 up      = {0,1,0};
    glm::vec3 awayFromSun   = glm::normalize(cometPos);
    glm::vec3 axis          = glm::cross(up, awayFromSun);
    float     sinA          = glm::length(axis);
    if (sinA > 0.001f) {
      float cosA = glm::clamp(glm::dot(up, awayFromSun), -1.0f, 1.0f);
      renderCommands[25].transform.rotation =
        glm::angleAxis(glm::acos(cosA), axis / sinA);
    }
  }

  // ============================================================
  // 26-31. METEORS
  // ============================================================
  static const glm::vec3 meteorVel[6] = {
    {-11.0f, -8.0f, 3.5f}, {-13.0f, -9.5f, 5.0f},
    {-10.0f, -7.5f, 2.0f}, {-14.0f, -8.5f, 6.0f},
    {-12.0f,-10.0f, 4.5f}, { -9.0f, -7.0f, 3.0f}
  };
  static const glm::vec3 meteorReset[6] = {
    {-18.0f,18.0f, -6.0f}, {-14.0f,22.0f,  9.0f},
    {-20.0f,19.0f,-13.0f}, { -6.0f,25.0f,  5.0f},
    {-25.0f,16.0f, 16.0f}, {-10.0f,21.0f, -3.0f}
  };
  for (size_t i = 0; i < 6; i++) {
    renderCommands[26 + i].transform.position += meteorVel[i] * _dt;
    if (renderCommands[26 + i].transform.position.y < -12.0f)
      renderCommands[26 + i].transform.position = meteorReset[i];
  }

  // ============================================================
  // 32-431. ASTEROID BELT — individual orbital drift
  // Static arrays seeded to match LoadTestScene's srand(99) sequence
  // ============================================================
  static bool  asteroidInit      = false;
  static float asteroidAngle[400];
  static float asteroidRadius[400];
  static float asteroidY[400];
  static float asteroidSpeed[400];

  if (!asteroidInit) {
    asteroidInit = true;
    srand(99);
    for (int i = 0; i < 400; i++) {
      asteroidRadius[i] = 13.5f + (rand() % 300) / 100.0f; // matches Load
      asteroidAngle[i]  = (rand() % 628) / 100.0f;          // matches Load
      asteroidY[i]      = ((rand() % 100) - 50) / 100.0f;   // matches Load
      rand(); rand(); rand(); rand();                        // skip: scale r g b
      // Individual speed — slight variation around asteroid belt average (~0.37)
      asteroidSpeed[i]  = 0.30f + (rand() % 20) / 100.0f;
    }
  }

  for (int i = 0; i < 400; i++) {
    asteroidAngle[i] += asteroidSpeed[i] * _dt;
    renderCommands[32 + i].transform.position = {
      asteroidRadius[i] * glm::cos(asteroidAngle[i]),
      asteroidY[i],
      asteroidRadius[i] * glm::sin(asteroidAngle[i])
    };
  }

  // ============================================================
  // CAMERA-DEPENDENT: halo follow + star billboarding + star scale fade
  // ============================================================
  if (camera != nullptr) {
    const glm::vec3 camPos = camera->transform.position;
    const glm::vec3 up     = {0.0f, 1.0f, 0.0f};

    // Helper: rotate +Y normal to point toward 'dir'
    auto faceDir = [&](size_t idx, glm::vec3 dir) {
      float dist = glm::length(dir);
      if (dist < 0.001f) return;
      dir /= dist;
      glm::vec3 axis    = glm::cross(up, dir);
      float     sinAngle = glm::length(axis);
      if (sinAngle > 0.0001f) {
        float cosAngle = glm::clamp(glm::dot(up, dir), -1.0f, 1.0f);
        renderCommands[idx].transform.rotation =
          glm::angleAxis(glm::acos(cosAngle), axis / sinAngle);
      } else if (glm::dot(up, dir) < 0.0f) {
        renderCommands[idx].transform.rotation =
          glm::angleAxis(glm::pi<float>(), glm::vec3{1,0,0});
      }
    };

    // 16-18: Atmospheric halos — follow planet + face camera
    const glm::vec3 haloPlanets[3] = {earthPos, jupiterPos, saturnPos};
    for (size_t i = 0; i < 3; i++) {
      renderCommands[16 + i].transform.position = haloPlanets[i];
      faceDir(16 + i, camPos - haloPlanets[i]);
    }

    // 432-631: Stars — billboard + fade scale with camera distance
    static float starBaseScale[200] = {};
    static bool  starScaleInit      = false;
    if (!starScaleInit) {
      starScaleInit = true;
      for (size_t i = 0; i < 200; i++)
        starBaseScale[i] = renderCommands[432 + i].transform.scale.x;
    }

    for (size_t i = 0; i < 200; i++) {
      size_t idx = 432 + i;
      faceDir(idx, camPos - renderCommands[idx].transform.position);

      // Shrink star quad as camera approaches — prevents giant quads up close
      float camDist   = glm::length(camPos - renderCommands[idx].transform.position);
      float fadeScale = glm::clamp(camDist / 25.0f, 0.05f, 1.0f);
      renderCommands[idx].transform.scale = glm::vec3(starBaseScale[i] * fadeScale);
    }
  }
}

static void LoadMinecraftScene() {  
  textures.insert({
    "Dirt-Block",
    Renderer::Texture(System::PATH+"/assets/textures/dirt_block.png")
  });
  
  lights = {
    Renderer::Light(glm::vec3{0,1,0}, glm::vec4{1,0,0,1}),
    Renderer::Light(glm::vec3{0,1,0}, glm::vec4{0,1,0,1}),
    Renderer::Light(glm::vec3{0,1,0}, glm::vec4{0,0,1,1}),
    Renderer::Light(glm::vec3{0,1,0}, glm::vec4{1,1,1,1}),
  };

  {
    struct MeshData {
      std::vector<Renderer::Mesh::Vertex> vertices;
      std::vector<Renderer::Mesh::Index> indices;
    };

    auto GenerateCube = [](MeshData &_meshData, const glm::vec3 _position) {
      std::vector<glm::vec3> verts = {
        _position + glm::vec3{-.5f,-.5f, .5f},
        _position + glm::vec3{-.5f, .5f, .5f},
        _position + glm::vec3{ .5f, .5f, .5f},
        _position + glm::vec3{ .5f,-.5f, .5f},

        _position + glm::vec3{-.5f,-.5f,-.5f},
        _position + glm::vec3{-.5f, .5f,-.5f},
        _position + glm::vec3{ .5f, .5f,-.5f},
        _position + glm::vec3{ .5f,-.5f,-.5f},
      };
      std::vector<Renderer::Mesh::Index> indices = {
        0,1,2, 0,2,3, //+z
        7,6,5, 7,5,4, //-z

        0,3,7, 0,7,4, //-y
        1,5,6, 1,6,2, //+y

        0,4,5, 0,5,1, //-x
        2,6,7, 2,7,3, //+x
      };

      std::vector<Renderer::Mesh::Vertex> newVerts;
      const std::vector<glm::vec3> faceNormals = {
        { 0, 0, 1}, { 0, 0,-1},
        { 0,-1, 0}, { 0, 1, 0},
        {-1, 0, 0}, { 1, 0, 0}
      };
      const std::vector<glm::vec2> vertUVs = {
        {0,0}, {0,1}, {1,1}, {0,0}, {1,1}, {1,0}
      };
      for(int i = 0; i < indices.size(); i++) {
        newVerts.push_back(Renderer::Mesh::Vertex{verts[indices[i]], {1,1,1,1}, vertUVs[i % 6], faceNormals[i / 6]});
      }

      for(int i = 0; i < indices.size(); i++) indices[i] = _meshData.indices.size() + i;

      _meshData.vertices.insert(_meshData.vertices.begin(), newVerts.begin(), newVerts.end());
      _meshData.indices.insert(_meshData.indices.begin(), indices.begin(), indices.end());
    };

    MeshData meshData;
    static const glm::ivec3 chunkSize = {16,16,16};
    std::vector<std::vector<std::vector<uint8_t>>> chunkData;
    chunkData = std::vector<std::vector<std::vector<uint8_t>>>(chunkSize.x, std::vector<std::vector<uint8_t>>(chunkSize.y, std::vector<uint8_t>(chunkSize.z)));

    std::mt19937 gen(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<uint8_t> genBlock(0,1);
    for(int x = 0; x < chunkSize.x; x++) {
      for(int y = 0; y < chunkSize.y; y++) {
        for(int z = 0; z < chunkSize.z; z++) {
          chunkData[x][y][z] = genBlock(gen);
        }
      }
    }

    for(int x = 0; x < chunkSize.x; x++) {
      for(int y = 0; y < chunkSize.y; y++) {
        for(int z = 0; z < chunkSize.z; z++) {
          const uint8_t block = chunkData[x][y][z];

          if(block == 0) continue;

          GenerateCube(meshData, glm::vec3{glm::ivec3{x,y,z} - chunkSize / 2});
        }
      }
    }

    Renderer::Mesh mesh;
    mesh();

    mesh.setVertices(meshData.vertices, GL_STATIC_DRAW, false);
    mesh.setIndices(meshData.indices, GL_STATIC_DRAW, false);

    AddObject(std::move(mesh), Renderer::Transform(), "Lit", GL_TRIANGLES);
    SetAlbedoTex("Dirt-Block");
  }
}
static void UpdateMinecraftScene(float _dt) {
  static float t = 0;
  t += _dt;

  for(int i = 0; i < lights.size(); i++) {
    float lightT = t + glm::two_pi<float>() * i / 4.0f;

    lights[i].transform.position = glm::vec3{glm::cos(lightT) * 1.5f, 1, -glm::sin(lightT) * 1.5f};
  }
}
