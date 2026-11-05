// #pragma once

// #include <Renderer/API.hpp>
// #include <Renderer/Core/Transform.hpp>
// #include <Renderer/Core/Mesh.hpp>
// #include <glm/glm.hpp>
// #include <cstdint>
// #include <vector>

// namespace Renderer {
//   class RENDER3D_API MeshCreator {
//   public:
//     // ── Helpers ───────────────────────────────────────────────────────────────
//     static void SetMeshColor(Mesh &_mesh, glm::vec4 _color) noexcept;
//     static void ApplyTransform(Mesh &_mesh, const Transform &_transform) noexcept;
//     static void FlipWinding(Mesh &_mesh) noexcept;
//     static void RecalculateNormals(Mesh &_mesh) noexcept;
//     static Mesh MergeMeshes(const Mesh &_a, const Mesh &_b,
//                             GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);

//     // ── 2-D primitives ────────────────────────────────────────────────────────
//     static Mesh Triangle(const Transform &_transform = {}, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Quad(const Transform &_transform = {}, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Plane(const Transform &_transform = {}, uint32_t _cols = 1, uint32_t _rows = 1,
//                       GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Circle(const Transform &_transform = {}, uint32_t _segments = 32,
//                        GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Ring(const Transform &_transform = {}, float _innerRadius = 0.25f,
//                      uint32_t _segments = 32, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);

//     // ── 3-D solid primitives ──────────────────────────────────────────────────
//     static Mesh Cube(const Transform &_transform = {}, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh RoundedCube(const Transform &_transform = {}, float _bevelRadius = 0.1f,
//                             uint32_t _bevelSegments = 4, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Stairs(const Transform &_transform = {}, uint32_t _steps = 4,
//                        GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Cylinder(const Transform &_transform = {}, uint32_t _segments = 32,
//                          bool _caps = true, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Pipe(const Transform &_transform = {}, float _innerRadius = 0.25f,
//                      uint32_t _segments = 32, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Cone(const Transform &_transform = {}, uint32_t _segments = 32,
//                      bool _cap = true, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Pyramid(const Transform &_transform = {}, uint32_t _sides = 4,
//                         bool _cap = true, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Prism(const Transform &_transform = {}, uint32_t _sides = 3,
//                       bool _caps = true, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Sphere(const Transform &_transform = {}, uint32_t _rings = 16,
//                        uint32_t _segments = 32, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh IcoSphere(const Transform &_transform = {}, uint32_t _subdivisions = 2,
//                           GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh CubeSphere(const Transform &_transform = {}, uint32_t _segments = 8,
//                            GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Hemisphere(const Transform &_transform = {}, uint32_t _rings = 8,
//                            uint32_t _segments = 32, bool _upper = true, bool _cap = true,
//                            GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Capsule(const Transform &_transform = {}, uint32_t _rings = 8,
//                         uint32_t _segments = 32, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Torus(const Transform &_transform = {}, float _tubeRadius = 0.15f,
//                       uint32_t _rings = 32, uint32_t _segments = 16,
//                       GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh BezierTube(const Transform &_transform = {},
//                            glm::vec3 _p0 = {-0.5f,0,0}, glm::vec3 _p1 = {-0.5f,0.5f,0},
//                            glm::vec3 _p2 = {0.5f,0.5f,0}, glm::vec3 _p3 = {0.5f,0,0},
//                            float _radius = 0.05f, uint32_t _curveSegments = 20,
//                            uint32_t _tubeSides = 8, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Helix(const Transform &_transform = {}, float _tubeRadius = 0.05f,
//                       uint32_t _coils = 3, uint32_t _ringsPerCoil = 20, uint32_t _tubeSides = 10,
//                       GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Lathe(const Transform &_transform = {},
//                       const std::vector<glm::vec2> &_profile = {},
//                       uint32_t _segments = 32, GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh Frustum(const Transform &_transform = {}, float _fovYDeg = 60.f,
//                         float _aspect = 16.f/9.f, float _near = 0.1f, float _far = 10.f,
//                         GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);

//     // ── Wireframe (GL_LINES) ──────────────────────────────────────────────────
//     static Mesh WireGrid(const Transform &_transform = {}, uint32_t _cols = 10, uint32_t _rows = 10,
//                          GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireAxes(const Transform &_transform = {}, float _length = 1.f,
//                          GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireBox(glm::vec3 _min = {-0.5f,-0.5f,-0.5f}, glm::vec3 _max = {0.5f,0.5f,0.5f},
//                         GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireSphere(const Transform &_transform = {}, uint32_t _segments = 32,
//                            GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireCapsule(const Transform &_transform = {}, uint32_t _segments = 32,
//                             GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireCylinder(const Transform &_transform = {}, uint32_t _segments = 32,
//                              GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireTorus(const Transform &_transform = {}, float _tubeRadius = 0.15f,
//                           uint32_t _rings = 32, uint32_t _segments = 8,
//                           GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireFrustum(const Transform &_transform = {}, float _fovYDeg = 60.f,
//                             float _aspect = 16.f/9.f, float _near = 0.1f, float _far = 10.f,
//                             GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);

//     // ── Gizmos ────────────────────────────────────────────────────────────────
//     static Mesh Arrow(const Transform &_transform = {}, uint32_t _segments = 16,
//                       GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh WireArrow(const Transform &_transform = {},
//                           GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh MoveGizmo(float _scale = 1.f, uint32_t _segments = 12,
//                           GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh RotateGizmo(float _scale = 1.f, uint32_t _ringSegments = 64,
//                             uint32_t _tubeSegments = 10,
//                             GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//     static Mesh ScaleGizmo(float _scale = 1.f, uint32_t _segments = 12,
//                            GLenum _usage = GL_STATIC_DRAW, bool _saveCPUSize = true);
//   };
// }