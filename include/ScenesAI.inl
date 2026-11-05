#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// Scenes.hpp
//
// Include this in main.cpp AFTER the Renderer::RenderCommand class definition
// and AFTER the static renderCommands / meshes / shaders declarations, e.g.:
//
//   static std::vector<Renderer::RenderCommand> renderCommands;
//   static std::vector<Renderer::Mesh>          meshes;
//   static std::map<std::string,Renderer::Shader> shaders;
//   #include "Scenes.hpp"
//
// Assumed Transform fields: .position (vec3), .rotation (quat), .scale (vec3).
// Each Load clears the previous scene first.
// Each Update takes a delta-time in seconds.
// ─────────────────────────────────────────────────────────────────────────────

#include <Renderer/Utils/MeshCreatorAI.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <string>

// ─────────────────────────────────────────────────────────────────────────────
// Internal helpers (anonymous namespace — this file is included in one TU only)
// ─────────────────────────────────────────────────────────────────────────────
namespace {
using MC = Renderer::MeshCreator;

inline void SceneClear() {
  renderCommands.clear();
  meshes.clear();
}

// Reserve space so push_back never reallocates mid-scene and invalidates pointers.
inline void SceneReserve(size_t n) {
  meshes.reserve(meshes.size() + n);
  renderCommands.reserve(renderCommands.size() + n);
}

// Push a mesh and immediately create its render command. Reserve first!
inline size_t Push(Renderer::Mesh       mesh,
                   Renderer::Transform  t        = {},
                   const std::string   &shader   = "Unlit",
                   GLenum               drawMode = GL_TRIANGLES) {
  meshes.push_back(std::move(mesh));
  renderCommands.push_back({ &meshes.back(), &shaders[shader], t, drawMode });
  return renderCommands.size() - 1;
}

// Recolour the mesh that was just pushed.
inline void PushColor(glm::vec4 col) {
  MC::SetMeshColor(meshes.back(), col);
}

// Axis-angle quaternion shorthand.
inline glm::quat QAA(glm::vec3 axis, float deg) {
  return glm::angleAxis(glm::radians(deg), glm::normalize(axis));
}

// Make a transform from position only.
inline Renderer::Transform T(glm::vec3 pos) {
  Renderer::Transform t;
  t.position = pos;
  return t;
}

// Make a transform from position + uniform scale.
inline Renderer::Transform TS(glm::vec3 pos, float scale) {
  Renderer::Transform t;
  t.position = pos;
  t.scale    = { scale, scale, scale };
  return t;
}

// Make a transform from position + non-uniform scale.
inline Renderer::Transform TSv(glm::vec3 pos, glm::vec3 scale) {
  Renderer::Transform t;
  t.position = pos;
  t.scale    = scale;
  return t;
}
} // anonymous namespace


// =============================================================================
//  SCENE 1 — Solar System
//  Objects: sun, mercury, venus, earth, mars, saturn, saturn-ring, moon
// =============================================================================

static struct {
  size_t sun, mercury, venus, earth, mars, saturn, saturnRing, moon;
  float  tMercury=0, tVenus=0, tEarth=0, tMars=0, tSaturn=0, tMoon=0;
} SS;

inline void LoadSolarSystem() {
  SceneClear();
  SceneReserve(8);

  SS.sun        = Push(MC::IcoSphere({}, 3),     TS({0,0,0}, 1.5f));
  PushColor({1.0f, 0.95f, 0.3f, 1});

  SS.mercury    = Push(MC::Sphere({}, 8, 16),    TS({3,0,0}, 0.18f));
  PushColor({0.6f, 0.6f, 0.6f, 1});

  SS.venus      = Push(MC::Sphere({}, 12, 24),   TS({5,0,0}, 0.35f));
  PushColor({0.9f, 0.85f, 0.5f, 1});

  SS.earth      = Push(MC::CubeSphere({}, 6),    TS({7,0,0}, 0.38f));
  PushColor({0.25f, 0.5f, 0.9f, 1});

  SS.mars       = Push(MC::IcoSphere({}, 2),     TS({9,0,0}, 0.25f));
  PushColor({0.8f, 0.3f, 0.1f, 1});

  SS.saturn     = Push(MC::Sphere({}, 16, 32),   TS({13,0,0}, 0.9f));
  PushColor({0.9f, 0.85f, 0.65f, 1});

  SS.saturnRing = Push(MC::Torus({}, 0.08f, 48, 8), TS({13,0,0}, 1.0f));
  PushColor({0.75f, 0.65f, 0.45f, 0.8f});

  SS.moon       = Push(MC::Capsule({}, 4, 12),   TS({8.6f,0,0}, 0.12f));
  PushColor({0.75f, 0.75f, 0.75f, 1});
}

inline void UpdateSolarSystem(float _dt) {
  SS.tMercury += _dt * 1.60f;
  SS.tVenus   += _dt * 1.17f;
  SS.tEarth   += _dt * 1.00f;
  SS.tMars    += _dt * 0.80f;
  SS.tSaturn  += _dt * 0.43f;
  SS.tMoon    += _dt * 3.50f;

  auto orbit = [](float angle, float radius, float yOff = 0) -> glm::vec3 {
    return { radius * std::cos(angle), yOff, radius * std::sin(angle) };
  };

  renderCommands[SS.sun].transform.rotation =
    QAA({0,1,0}, glm::degrees(SS.tEarth * 0.1f));

  renderCommands[SS.mercury].transform.position = orbit(SS.tMercury, 3.0f);
  renderCommands[SS.venus  ].transform.position = orbit(SS.tVenus,   5.0f);
  renderCommands[SS.earth  ].transform.position = orbit(SS.tEarth,   7.0f);
  renderCommands[SS.mars   ].transform.position = orbit(SS.tMars,    9.0f);

  glm::vec3 saturnPos = orbit(SS.tSaturn, 13.0f);
  renderCommands[SS.saturn    ].transform.position = saturnPos;
  renderCommands[SS.saturnRing].transform.position = saturnPos;
  renderCommands[SS.saturnRing].transform.rotation = QAA({1,0,0}, 20.0f);

  glm::vec3 earthPos = renderCommands[SS.earth].transform.position;
  renderCommands[SS.moon].transform.position =
    earthPos + orbit(SS.tMoon, 0.6f);
}


// =============================================================================
//  SCENE 2 — Dungeon
//  Objects: floor, 4 walls, 4 pillars, stairs, 2 boulders, archway ring
// =============================================================================

static struct {
  size_t torchBase, torchFlame;
  float  tFlame = 0;
} DG;

inline void LoadDungeon() {
  SceneClear();
  SceneReserve(15);

  const glm::vec4 stone  = { 0.45f, 0.42f, 0.38f, 1 };
  const glm::vec4 dark   = { 0.25f, 0.23f, 0.20f, 1 };
  const glm::vec4 mortar = { 0.55f, 0.53f, 0.50f, 1 };

  // Floor
  Push(MC::Plane({}, 8, 8), TSv({0,-0.5f,0}, {12,1,12}));
  PushColor(stone);

  // Walls — scaled cubes (thin slabs)
  Push(MC::Cube(), TSv({ 0,  2.0f,  6.0f}, {12, 5, 0.4f})); PushColor(dark);  // North
  Push(MC::Cube(), TSv({ 0,  2.0f, -6.0f}, {12, 5, 0.4f})); PushColor(dark);  // South
  Push(MC::Cube(), TSv({ 6,  2.0f,  0.0f}, {0.4f, 5, 12})); PushColor(dark);  // East
  Push(MC::Cube(), TSv({-6,  2.0f,  0.0f}, {0.4f, 5, 12})); PushColor(dark);  // West

  // Corner pillars
  for (int dx : {-1, 1})
    for (int dz : {-1, 1}) {
      Push(MC::Cylinder({}, 12), TSv({dx*5.5f, 2.0f, dz*5.5f}, {0.6f,5,0.6f}));
      PushColor(mortar);
    }

  // Staircase
  Push(MC::Stairs({}, 6), TSv({0, 0.5f, -3.5f}, {2, 2, 4}));
  PushColor(stone);

  // Boulders
  Push(MC::RoundedCube({}, 0.15f, 3), TS({-2.5f, -0.1f, 2.0f}, 0.7f));
  PushColor({0.4f,0.38f,0.35f,1});
  Push(MC::RoundedCube({}, 0.2f, 3), TS({2.0f, -0.2f, -1.5f}, 0.5f));
  PushColor({0.4f,0.38f,0.35f,1});

  // Archway ring (torus over the staircase entrance)
  Push(MC::Torus({}, 0.07f, 32, 8), TSv({0, 2.5f, -1.5f}, {1.8f, 1.8f, 1.8f}));
  PushColor(mortar);

  // Torch: shaft + flame tip
  DG.torchBase = Push(MC::Cylinder({}, 8, false), TSv({3.5f, 0.8f, -4.5f}, {0.08f, 0.6f, 0.08f}));
  PushColor({0.35f, 0.22f, 0.1f, 1});

  DG.torchFlame = Push(MC::Cone({}, 10, false), TSv({3.5f, 1.4f, -4.5f}, {0.15f, 0.25f, 0.15f}));
  PushColor({1.0f, 0.5f, 0.05f, 1});
}

inline void UpdateDungeon(float _dt) {
  DG.tFlame += _dt * 6.0f;
  // Flicker the torch flame color and slight scale pulse
  float flicker = 0.85f + 0.15f * std::sin(DG.tFlame + std::sin(DG.tFlame * 2.3f));
  MC::SetMeshColor(meshes[DG.torchFlame], {1.0f, 0.45f * flicker, 0.02f, 1});
  float s = 0.14f + 0.03f * std::sin(DG.tFlame * 1.7f);
  renderCommands[DG.torchFlame].transform.scale = {s, 0.22f + 0.05f*flicker, s};
}


// =============================================================================
//  SCENE 3 — Sci-Fi Space Station
//  Objects: hub, 4 arms, 2 docking tori, 2 tubes, 2 escape pods, solar panel
// =============================================================================

static struct {
  size_t hubStart;   // index of first RC in this scene
  float  tStation=0, tPods=0;
} SFX;

inline void LoadScifiStation() {
  SceneClear();
  SceneReserve(12);
  SFX.hubStart = 0;

  const glm::vec4 metal  = {0.7f, 0.75f, 0.8f, 1};
  const glm::vec4 dark   = {0.2f, 0.22f, 0.25f, 1};
  const glm::vec4 accent = {0.3f, 0.8f,  1.0f, 1};
  const glm::vec4 pod    = {0.85f,0.85f, 0.9f, 1};

  // Central hub cylinder
  Push(MC::Cylinder({}, 24), TSv({0,0,0}, {1.5f, 0.8f, 1.5f})); PushColor(metal);

  // 4 arms (+X, -X, +Z, -Z)
  for (auto [pos, sc] : std::initializer_list<std::pair<glm::vec3,glm::vec3>>{
    {{ 2.5f,0,0},{4,0.35f,0.35f}}, {{-2.5f,0,0},{4,0.35f,0.35f}},
    {{0,0, 2.5f},{0.35f,0.35f,4}}, {{0,0,-2.5f},{0.35f,0.35f,4}} }) {
    Renderer::Transform t; t.position=pos; t.scale=sc;
    Push(MC::Cylinder({}, 16), t); PushColor(dark);
  }

  // Docking rings at end of +X and -X arms
  Push(MC::Torus({}, 0.07f, 32, 10), TSv({ 4.5f, 0, 0}, {0.9f,0.9f,0.9f})); PushColor(accent);
  Push(MC::Torus({}, 0.07f, 32, 10), TSv({-4.5f, 0, 0}, {0.9f,0.9f,0.9f})); PushColor(accent);

  // BezierTube conduits between hub and +Z / -Z arms
  Push(MC::BezierTube({}, {0,0.3f,0.6f},{0.8f,0.6f,1.5f},{-0.8f,0.6f,2.5f},{0,0.3f,3.5f}, 0.04f, 14, 7));
  PushColor(accent);
  Push(MC::BezierTube({}, {0,0.3f,-0.6f},{0.8f,0.6f,-1.5f},{-0.8f,0.6f,-2.5f},{0,0.3f,-3.5f}, 0.04f, 14, 7));
  PushColor(accent);

  // Escape pods orbiting the hub
  Push(MC::Capsule({}, 6, 16), TS({ 1.8f, 1.1f, 0}, 0.3f)); PushColor(pod);
  Push(MC::Capsule({}, 6, 16), TS({-1.8f, 1.1f, 0}, 0.3f)); PushColor(pod);

  // Solar panel (flat ring / quad pair)
  Push(MC::Plane({}, 1, 1), TSv({0, 0.5f, 4.5f}, {2.5f, 1, 0.8f})); PushColor({0.15f,0.3f,0.9f,0.85f});
}

inline void UpdateScifiStation(float _dt) {
  SFX.tStation += _dt * 0.08f;  // slow station rotation
  SFX.tPods    += _dt * 0.9f;

  glm::quat stationRot = QAA({0,1,0}, glm::degrees(SFX.tStation));
  for (size_t i = SFX.hubStart; i < renderCommands.size() - 2; ++i)
    renderCommands[i].transform.rotation = stationRot;

  // Escape pods orbit the hub independently
  size_t p0 = renderCommands.size() - 3;
  size_t p1 = renderCommands.size() - 2;
  renderCommands[p0].transform.position = {
    1.8f*std::cos(SFX.tPods), 1.1f, 1.8f*std::sin(SFX.tPods) };
  renderCommands[p1].transform.position = {
    1.8f*std::cos(SFX.tPods + glm::pi<float>()), 1.1f,
    1.8f*std::sin(SFX.tPods + glm::pi<float>()) };
}


// =============================================================================
//  SCENE 4 — Primitive Showcase
//  Every shape laid out in a grid, each rotating on its own Y axis.
// =============================================================================

static struct {
  size_t start, count;
  float  t = 0;
} PSC;

inline void LoadPrimitiveShowcase() {
  SceneClear();
  // 1 floor + 36 primitives (6 cols x 6 rows)
  SceneReserve(37);

  const float SP = 3.5f; // spacing between items

  // Helper: grid position, row 0 is nearest, items sit at y=0
  auto gp = [&](int col, int row) -> glm::vec3 {
    return { (col - 2.5f) * SP, 0.0f, (row - 2.5f) * SP };
  };

  // ── Dark floor so shapes stand out ───────────────────────────────────────
  Push(MC::Plane({}, 24, 24), TSv({0, -0.52f, 0}, {26, 1, 26}));
  PushColor({0.08f, 0.08f, 0.08f, 1});

  PSC.start = 1;   // floor occupies index 0
  PSC.count = 36;

  // ── Row 0: 2-D Shapes ────────────────────────────────────────────────────
  // Triangle
  Push(MC::Triangle(), T(gp(0,0)));
  PushColor({1.0f, 0.35f, 0.35f, 1});

  // Quad
  Push(MC::Quad(), T(gp(1,0)));
  PushColor({1.0f, 0.65f, 0.2f, 1});

  // Circle — high segment count for smooth edge
  Push(MC::Circle({}, 64), T(gp(2,0)));
  PushColor({1.0f, 1.0f, 0.3f, 1});

  // Ring / Annulus
  Push(MC::Ring({}, 0.4f, 64), T(gp(3,0)));
  PushColor({0.4f, 1.0f, 0.4f, 1});

  // Subdivided Plane (shows grid topology)
  Push(MC::Plane({}, 6, 6), T(gp(4,0)));
  PushColor({0.3f, 0.9f, 1.0f, 1});

  // Cube
  Push(MC::Cube(), T(gp(5,0)));
  PushColor({0.4f, 0.55f, 1.0f, 1});

  // ── Row 1: Spheres & Rounded Solids ──────────────────────────────────────
  // RoundedCube
  Push(MC::RoundedCube({}, 0.12f, 4), T(gp(0,1)));
  PushColor({0.75f, 0.35f, 1.0f, 1});

  // UV Sphere (smooth, high res)
  Push(MC::Sphere({}, 20, 40), T(gp(1,1)));
  PushColor({1.0f, 0.4f, 0.85f, 1});

  // IcoSphere (uniform triangles, no poles)
  Push(MC::IcoSphere({}, 3), T(gp(2,1)));
  PushColor({1.0f, 0.6f, 0.25f, 1});

  // CubeSphere (uniform quads)
  Push(MC::CubeSphere({}, 10), T(gp(3,1)));
  PushColor({0.25f, 0.85f, 1.0f, 1});

  // Hemisphere (upper cap)
  Push(MC::Hemisphere({}, 10, 40, true, true), T(gp(4,1)));
  PushColor({0.5f, 1.0f, 0.55f, 1});

  // Hemisphere (lower cap)
  Push(MC::Hemisphere({}, 10, 40, false, true), T(gp(5,1)));
  PushColor({0.5f, 0.65f, 1.0f, 1});

  // ── Row 2: Extruded / Rotated Solids ─────────────────────────────────────
  // Cylinder (smooth, capped)
  Push(MC::Cylinder({}, 40, true), T(gp(0,2)));
  PushColor({1.0f, 0.45f, 0.45f, 1});

  // Pipe (hollow cylinder)
  Push(MC::Pipe({}, 0.32f, 40), T(gp(1,2)));
  PushColor({0.45f, 1.0f, 0.45f, 1});

  // Cone
  Push(MC::Cone({}, 40, true), T(gp(2,2)));
  PushColor({0.45f, 0.45f, 1.0f, 1});

  // Pyramid (4-sided)
  Push(MC::Pyramid({}, 4, true), T(gp(3,2)));
  PushColor({1.0f, 1.0f, 0.35f, 1});

  // Prism (triangular)
  Push(MC::Prism({}, 3, true), T(gp(4,2)));
  PushColor({1.0f, 0.4f, 1.0f, 1});

  // Capsule
  Push(MC::Capsule({}, 10, 40), T(gp(5,2)));
  PushColor({0.35f, 1.0f, 1.0f, 1});

  // ── Row 3: Complex / Swept Shapes ────────────────────────────────────────
  // Torus (donut)
  Push(MC::Torus({}, 0.22f, 48, 20), T(gp(0,3)));
  PushColor({1.0f, 0.75f, 0.2f, 1});

  // Stairs — 8 steps, big enough to read clearly
  Push(MC::Stairs({}, 8), T(gp(1,3)));
  PushColor({0.85f, 0.75f, 0.6f, 1});

  // Helix (spring/coil)
  Push(MC::Helix({}, 0.07f, 5, 28, 14), T(gp(2,3)));
  PushColor({0.5f, 1.0f, 0.55f, 1});

  // BezierTube — S-curve in XY
  Push(MC::BezierTube({},
    {-0.45f,-0.45f, 0.0f}, {-0.45f, 0.45f, 0.0f},
    { 0.45f,-0.45f, 0.0f}, { 0.45f, 0.45f, 0.0f},
    0.07f, 28, 12), T(gp(3,3)));
  PushColor({1.0f, 0.45f, 0.85f, 1});

  // Lathe — vase profile revolved around Y
  Push(MC::Lathe({},
    std::vector<glm::vec2>{
      {0.04f, -0.5f}, {0.28f, -0.35f}, {0.18f, -0.1f},
      {0.32f,  0.1f}, {0.22f,  0.35f}, {0.08f,  0.5f}},
    40), T(gp(4,3)));
  PushColor({0.95f, 0.6f, 0.3f, 1});

  // Frustum (solid)
  Push(MC::Frustum({}, 55.0f, 1.777f, 0.08f, 1.2f), T(gp(5,3)));
  PushColor({0.65f, 0.65f, 1.0f, 1});

  // ── Row 4: Wireframe Shapes ───────────────────────────────────────────────
  // WireGrid
  Push(MC::WireGrid({}, 10, 10), T(gp(0,4)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireAxes (X/Y/Z coloured lines)
  Push(MC::WireAxes({}, 0.5f), T(gp(1,4)), "Unlit", GL_LINES);
  // no PushColor — axes have baked X/Y/Z colours

  // WireBox
  Push(MC::WireBox({-0.5f,-0.5f,-0.5f}, {0.5f,0.5f,0.5f}), T(gp(2,4)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireSphere
  Push(MC::WireSphere({}, 48), T(gp(3,4)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireCapsule
  Push(MC::WireCapsule({}, 32), T(gp(4,4)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireCylinder
  Push(MC::WireCylinder({}, 32), T(gp(5,4)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // ── Row 5: Wireframe cont. + Gizmos ──────────────────────────────────────
  // WireTorus
  Push(MC::WireTorus({}, 0.22f, 32, 10), T(gp(0,5)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireFrustum
  Push(MC::WireFrustum({}, 55.0f, 1.777f, 0.08f, 1.2f), T(gp(1,5)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // Arrow (solid)
  Push(MC::Arrow({}, 20), T(gp(2,5)));
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // WireArrow
  Push(MC::WireArrow(), T(gp(3,5)), "Unlit", GL_LINES);
  PushColor({0.85f, 0.85f, 0.85f, 1});

  // MoveGizmo — baked X/Y/Z colours, no PushColor
  Push(MC::MoveGizmo(0.6f, 16), T(gp(4,5)));

  // RotateGizmo — baked colours
  Push(MC::RotateGizmo(0.6f, 64, 12), T(gp(5,5)));

  // Note: ScaleGizmo not included to maintain 6×6 = 36 items.
  // Add a 7th row item at gp(0,6) if desired.
}

inline void UpdatePrimitiveShowcase(float _dt) {
  PSC.t += _dt;
  // Rotate every showcased primitive slowly on Y; each at a slightly
  // different speed so they don't all align at once.
  for (size_t i = PSC.start; i < PSC.start + PSC.count && i < renderCommands.size(); ++i) {
    float speed = 18.0f + 7.0f * static_cast<float>((i - PSC.start) % 6);
    float angle = PSC.t * speed;
    renderCommands[i].transform.rotation = QAA({0,1,0}, angle);
  }
}


// =============================================================================
//  SCENE 5 — Gizmo Scene
//  Three transform gizmos, helix pillars, orbiting torus rings, wire overlay
// =============================================================================

static struct {
  size_t ring0, ring1, ring2;
  float  tRings=0, tGizmos=0;
} GZ;

inline void LoadGizmoScene() {
  SceneClear();
  SceneReserve(12);

  // Three transform gizmos side by side
  Push(MC::MoveGizmo  (0.9f, 12), T({-4, 0, 0}));
  Push(MC::RotateGizmo(0.9f, 48, 10), T({ 0, 0, 0}));
  Push(MC::ScaleGizmo (0.9f, 12), T({ 4, 0, 0}));

  // Helix pillars behind each gizmo
  Push(MC::Helix({}, 0.06f, 4, 20, 10), TSv({-4, 0, -1.5f}, {0.6f, 2.0f, 0.6f}));
  MC::SetMeshColor(meshes.back(), {0.4f,0.8f,1.0f,1});
  Push(MC::Helix({}, 0.06f, 4, 20, 10), TSv({ 0, 0, -1.5f}, {0.6f, 2.0f, 0.6f}));
  MC::SetMeshColor(meshes.back(), {0.9f,0.5f,1.0f,1});
  Push(MC::Helix({}, 0.06f, 4, 20, 10), TSv({ 4, 0, -1.5f}, {0.6f, 2.0f, 0.6f}));
  MC::SetMeshColor(meshes.back(), {0.4f,1.0f,0.6f,1});

  // Orbiting torus rings
  GZ.ring0 = Push(MC::Torus({}, 0.06f, 40, 8), TS({0,0,0}, 2.5f));
  MC::SetMeshColor(meshes.back(), {1.0f,0.3f,0.3f,0.9f});
  GZ.ring1 = Push(MC::Torus({}, 0.06f, 40, 8), TS({0,0,0}, 2.5f));
  MC::SetMeshColor(meshes.back(), {0.3f,1.0f,0.3f,0.9f});
  GZ.ring2 = Push(MC::Torus({}, 0.06f, 40, 8), TS({0,0,0}, 2.5f));
  MC::SetMeshColor(meshes.back(), {0.3f,0.3f,1.0f,0.9f});

  // Wire frustum floating above
  Push(MC::WireFrustum({}, 50.0f, 1.777f, 0.3f, 4.0f), T({0, 3.5f, 0}), "Unlit", GL_LINES);
  MC::SetMeshColor(meshes.back(), {1,1,0,1});

  // Ground wire grid
  Push(MC::WireGrid({}, 12, 12), TSv({0,-0.5f,0},{12,1,12}), "Unlit", GL_LINES);
  MC::SetMeshColor(meshes.back(), {0.3f,0.3f,0.3f,1});
}

inline void UpdateGizmoScene(float _dt) {
  GZ.tRings  += _dt;
  GZ.tGizmos += _dt * 20.0f; // degrees/s

  // Torus rings orbit in three orthogonal planes, each tilted
  renderCommands[GZ.ring0].transform.rotation =
    QAA({0,1,0}, glm::degrees(GZ.tRings * 0.8f));
  renderCommands[GZ.ring1].transform.rotation =
    QAA({1,0,0}, glm::degrees(GZ.tRings * 1.1f));
  renderCommands[GZ.ring2].transform.rotation =
    QAA({0,0,1}, glm::degrees(GZ.tRings * 0.6f));

  // Gently spin the three gizmos
  glm::quat spin = QAA({0,1,0}, GZ.tGizmos);
  renderCommands[0].transform.rotation = spin;
  renderCommands[1].transform.rotation = spin;
  renderCommands[2].transform.rotation = spin;
}