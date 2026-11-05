// #include <Renderer/Utils/MeshCreatorAI.hpp>
// #include <glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>
// #include <cmath>
// #include <algorithm>
// #include <map>

// using namespace Renderer;
// using V = Renderer::Mesh::Vertex;
// using I = Renderer::Mesh::Index;
// static constexpr float PI  = 3.14159265358979f;
// static constexpr float TAU = 6.28318530717959f;

// // ── Helpers ───────────────────────────────────────────────────────────────────

// void MeshCreator::SetMeshColor(Mesh &m, glm::vec4 c) noexcept {
//     m.editVertices([&](auto verts){
//         for (auto &vtx : verts) vtx.color = c;
//         return verts;
//     });
// }

// void MeshCreator::ApplyTransform(Mesh &m, const Transform &t) noexcept {
//     glm::mat4 mat = t.getViewMatrix();
//     m.editVertices([&](auto verts){
//         for (auto &vtx : verts) {
//             glm::vec4 p(vtx.position.x, vtx.position.y, vtx.position.z, 1.f);
//             p = mat * p;
//             vtx.position = {p.x, p.y, p.z};
//         }
//         return verts;
//     });
// }

// void MeshCreator::FlipWinding(Mesh &m) noexcept {
//     m.editIndices([](auto idx){
//         for (size_t i = 0; i + 2 < idx.size(); i += 3)
//             std::swap(idx[i+1], idx[i+2]);
//         return idx;
//     });
// }

// void MeshCreator::RecalculateNormals(Mesh &) noexcept {}  // stub

// Mesh MeshCreator::MergeMeshes(const Mesh &a, const Mesh &b, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     auto va = a.getVertices(); auto ia = a.getIndices();
//     auto vb = b.getVertices(); auto ib = b.getIndices();
//     uint32_t off = (uint32_t)va.size();
//     va.insert(va.end(), vb.begin(), vb.end());
//     for (auto id : ib) ia.push_back(I((uint32_t)id + off));
//     mesh.setVertices(va, u, s);
//     mesh.setIndices(ia, u, s);
//     return mesh;
// }

// // ── 2-D ──────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Triangle(const Transform &, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     // equilateral on XZ, facing +Y. For GL_CW +Y: use reversed fan order.
//     float r = 0.5f / std::cos(PI/6.f);
//     std::vector<V> v = {
//         V{{ 0.f,    0.f, -r*std::cos(0.f)},{1,1,1,1}},
//         V{{-0.5f,   0.f,  r*0.5f},{1,1,1,1}},
//         V{{ 0.5f,   0.f,  r*0.5f},{1,1,1,1}},
//     };
//     // Cross of (v1-v0)×(v2-v0): test with apex at -Z, left at +Z:
//     // reversed gives cross=-Y → GL_CW front=+Y
//     std::vector<I> idx = {0,2,1};
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::Quad(const Transform &, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     // back-left(-x,-z), back-right(+x,-z), front-right(+x,+z), front-left(-x,+z)
//     // cross=(1,0,0)×(1,0,1)=(0,-1,0)=-Y → GL_CW front=+Y ✓
//     std::vector<V> v = {
//         V{{-0.5f,0,-0.5f},{1,1,1,1}}, V{{0.5f,0,-0.5f},{1,1,1,1}},
//         V{{ 0.5f,0, 0.5f},{1,1,1,1}}, V{{-0.5f,0, 0.5f},{1,1,1,1}},
//     };
//     std::vector<I> idx = {0,1,2, 0,2,3};
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::Plane(const Transform &, uint32_t cols, uint32_t rows, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     cols = std::max(1u,cols); rows = std::max(1u,rows);
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t r=0; r<=rows; ++r)
//         for (uint32_t c=0; c<=cols; ++c)
//             v.push_back(V{{c/(float)cols-0.5f, 0, r/(float)rows-0.5f},{1,1,1,1}});
//     for (uint32_t r=0; r<rows; ++r)
//         for (uint32_t c=0; c<cols; ++c) {
//             uint32_t a=r*(cols+1)+c;
//             // same pattern as Quad: cross=-Y → GL_CW +Y
//             idx.insert(idx.end(),{I(a),I(a+1),I(a+cols+2), I(a),I(a+cols+2),I(a+cols+1)});
//         }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::Circle(const Transform &, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     v.push_back(V{{0,0,0},{1,1,1,1}});
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S;
//         v.push_back(V{{0.5f*std::cos(a),0,0.5f*std::sin(a)},{1,1,1,1}});
//     }
//     // reversed fan: center→ring[(i+1)%S]→ring[i] → cross=-Y → GL_CW front=+Y ✓
//     for (uint32_t i=0; i<S; ++i)
//         idx.insert(idx.end(),{I(0),I(1+(i+1)%S),I(1+i)});
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::Ring(const Transform &, float inner, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     inner = std::clamp(inner, 0.01f, 0.49f);
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S, c=std::cos(a), sn=std::sin(a);
//         v.push_back(V{{0.5f*c,0,0.5f*sn},{1,1,1,1}});   // outer [2i]
//         v.push_back(V{{inner*c,0,inner*sn},{1,1,1,1}});  // inner [2i+1]
//     }
//     for (uint32_t i=0; i<S; ++i) {
//         uint32_t o0=2*i, i0=2*i+1, o1=2*((i+1)%S), i1=2*((i+1)%S)+1;
//         // +Y facing: (o1,o0,i0) and (o1,i0,i1) → cross=-Y ✓
//         idx.insert(idx.end(),{I(o1),I(o0),I(i0), I(o1),I(i0),I(i1)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Cube ─────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Cube(const Transform &, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v = {
//         V{{-1,-1, 1},{1,1,1,1}}, V{{-1, 1, 1},{1,1,1,1}},
//         V{{ 1, 1, 1},{1,1,1,1}}, V{{ 1,-1, 1},{1,1,1,1}},
//         V{{-1,-1,-1},{1,1,1,1}}, V{{-1, 1,-1},{1,1,1,1}},
//         V{{ 1, 1,-1},{1,1,1,1}}, V{{ 1,-1,-1},{1,1,1,1}},
//     };
//     std::vector<I> idx = {
//         0,4,5, 0,5,1,  6,7,3, 6,3,2,
//         0,3,7, 0,7,4,  1,5,6, 1,6,2,
//         7,6,5, 7,5,4,  0,1,2, 0,2,3,
//     };
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::RoundedCube(const Transform &t, float, uint32_t, GLenum u, bool s) {
//     return CubeSphere(t, 4, u, s);
// }

// // ── Stairs ───────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Stairs(const Transform &, uint32_t n, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     n = std::max(1u,n);
//     std::vector<V> v; std::vector<I> idx;
//     float sh = 1.f/n, sd = 1.f/n;
//     auto A = [&](float x, float y, float z){ v.push_back(V{{x,y,z},{1,1,1,1}}); };
//     auto Q = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t d){
//         idx.insert(idx.end(),{I(a),I(b),I(c),I(a),I(c),I(d)}); };
//     auto T = [&](uint32_t a, uint32_t b, uint32_t c){
//         idx.insert(idx.end(),{I(a),I(b),I(c)}); };

//     for (uint32_t i=0; i<n; ++i) {
//         float y0=-0.5f+i*sh, y1=y0+sh, zf=0.5f-i*sd, zb=zf-sd;
//         // riser facing +Z: BL→TL→TR→BR
//         uint32_t rb=(uint32_t)v.size();
//         A(-0.5f,y0,zf); A(-0.5f,y1,zf); A(0.5f,y1,zf); A(0.5f,y0,zf);
//         Q(rb,rb+1,rb+2,rb+3);
//         // tread facing +Y: back-left→back-right→front-right→front-left
//         uint32_t tb=(uint32_t)v.size();
//         A(-0.5f,y1,zb); A(0.5f,y1,zb); A(0.5f,y1,zf); A(-0.5f,y1,zf);
//         Q(tb,tb+1,tb+2,tb+3);
//     }
//     // bottom face facing -Y: front-left→front-right→back-right→back-left
//     uint32_t bot=(uint32_t)v.size();
//     A(-0.5f,-0.5f,0.5f); A(0.5f,-0.5f,0.5f); A(0.5f,-0.5f,-0.5f); A(-0.5f,-0.5f,-0.5f);
//     Q(bot,bot+1,bot+2,bot+3);
//     // back face facing -Z
//     uint32_t bk=(uint32_t)v.size();
//     A(0.5f,-0.5f,-0.5f); A(0.5f,0.5f,-0.5f); A(-0.5f,0.5f,-0.5f); A(-0.5f,-0.5f,-0.5f);
//     Q(bk,bk+1,bk+2,bk+3);
//     // side caps
//     std::vector<std::pair<float,float>> prof;
//     prof.push_back({-0.5f, 0.5f});
//     for (uint32_t i=0; i<n; ++i) {
//         float y1=-0.5f+(i+1)*sh, zf=0.5f-i*sd, zb=zf-sd;
//         prof.push_back({y1,zf}); prof.push_back({y1,zb});
//     }
//     prof.push_back({-0.5f,-0.5f});
//     // left (-X): reversed fan
//     uint32_t lb=(uint32_t)v.size();
//     for (auto &p : prof) A(-0.5f,p.first,p.second);
//     for (uint32_t j=1; j+1<(uint32_t)prof.size(); ++j) T(lb,lb+j+1,lb+j);
//     // right (+X): normal fan
//     uint32_t rb2=(uint32_t)v.size();
//     for (auto &p : prof) A(0.5f,p.first,p.second);
//     for (uint32_t j=1; j+1<(uint32_t)prof.size(); ++j) T(rb2,rb2+j,rb2+j+1);

//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Cylinder ─────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Cylinder(const Transform &, uint32_t S, bool caps, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     uint32_t rb=(uint32_t)v.size();
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S, c=std::cos(a), sn=std::sin(a);
//         v.push_back(V{{0.5f*c,-0.5f,0.5f*sn},{1,1,1,1}}); // BL (b+0)
//         v.push_back(V{{0.5f*c, 0.5f,0.5f*sn},{1,1,1,1}}); // TL (b+1)
//     }
//     // sides: TL,TR,BR and TL,BR,BL → CW from outside ✓
//     for (uint32_t i=0; i<S; ++i) {
//         uint32_t b0=rb+2*i, b1=rb+2*((i+1)%S);
//         uint32_t BL=b0, TL=b0+1, TR=b1+1, BR=b1;
//         idx.insert(idx.end(),{I(TL),I(TR),I(BR), I(TL),I(BR),I(BL)});
//     }
//     if (caps) {
//         uint32_t bc=(uint32_t)v.size();
//         v.push_back(V{{0,-0.5f,0},{1,1,1,1}});
//         // normal fan → cross=+Y → GL_CW front=-Y ✓
//         for (uint32_t i=0; i<S; ++i)
//             idx.insert(idx.end(),{I(bc),I(rb+2*i),I(rb+2*((i+1)%S))});
//         uint32_t tc=(uint32_t)v.size();
//         v.push_back(V{{0, 0.5f,0},{1,1,1,1}});
//         // reversed fan → cross=-Y → GL_CW front=+Y ✓
//         for (uint32_t i=0; i<S; ++i)
//             idx.insert(idx.end(),{I(tc),I(rb+2*((i+1)%S)+1),I(rb+2*i+1)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Pipe ─────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Pipe(const Transform &, float inner, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     inner = std::clamp(inner, 0.01f, 0.49f);
//     std::vector<V> v; std::vector<I> idx;
//     uint32_t ob=0;
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S, c=std::cos(a), sn=std::sin(a);
//         v.push_back(V{{0.5f*c,-0.5f,0.5f*sn},{1,1,1,1}});   // 4i+0 outer bot
//         v.push_back(V{{0.5f*c, 0.5f,0.5f*sn},{1,1,1,1}});   // 4i+1 outer top
//         v.push_back(V{{inner*c,-0.5f,inner*sn},{1,1,1,1}}); // 4i+2 inner bot
//         v.push_back(V{{inner*c, 0.5f,inner*sn},{1,1,1,1}}); // 4i+3 inner top
//     }
//     for (uint32_t i=0; i<S; ++i) {
//         uint32_t b0=4*i, b1=4*((i+1)%S);
//         // outer wall (outward): TL,TR,BR,BL
//         idx.insert(idx.end(),{I(b0+1),I(b1+1),I(b1),   I(b0+1),I(b1),I(b0)});
//         // inner wall (inward = reversed): BL,BR,TR,TL = b+2,b+3 going opposite
//         idx.insert(idx.end(),{I(b0+2),I(b1+2),I(b1+3), I(b0+2),I(b1+3),I(b0+3)});
//         // top annulus (+Y): needs cross=-Y
//         idx.insert(idx.end(),{I(b1+1),I(b1+3),I(b0+3), I(b1+1),I(b0+3),I(b0+1)});
//         // bottom annulus (-Y): needs cross=+Y
//         idx.insert(idx.end(),{I(b0),I(b0+2),I(b1+2),   I(b0),I(b1+2),I(b1)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Cone ─────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Cone(const Transform &, uint32_t S, bool cap, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     uint32_t apx=0;
//     v.push_back(V{{0,0.5f,0},{1,1,1,1}});
//     uint32_t rb=1;
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S;
//         v.push_back(V{{0.5f*std::cos(a),-0.5f,0.5f*std::sin(a)},{1,1,1,1}});
//     }
//     // reversed fan: apex→ring[(i+1)%S]→ring[i] → CW from outside ✓
//     for (uint32_t i=0; i<S; ++i)
//         idx.insert(idx.end(),{I(apx),I(rb+(i+1)%S),I(rb+i)});
//     if (cap) {
//         uint32_t cc=(uint32_t)v.size();
//         v.push_back(V{{0,-0.5f,0},{1,1,1,1}});
//         for (uint32_t i=0; i<S; ++i)
//             idx.insert(idx.end(),{I(cc),I(rb+i),I(rb+(i+1)%S)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Pyramid ──────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Pyramid(const Transform &, uint32_t sides, bool cap, GLenum u, bool s) {
//     return Cone({}, sides, cap, u, s); // pyramid = cone with low segment count
// }

// // ── Prism ────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Prism(const Transform &, uint32_t sides, bool caps, GLenum u, bool s) {
//     return Cylinder({}, sides, caps, u, s);
// }

// // ── Sphere ───────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Sphere(const Transform &, uint32_t R, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     R = std::max(2u,R); S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     v.push_back(V{{0,0.5f,0},{1,1,1,1}}); // north pole
//     for (uint32_t r=1; r<=R; ++r) {
//         float th=PI*r/(R+1), y=0.5f*std::cos(th), xzr=0.5f*std::sin(th);
//         for (uint32_t i=0; i<S; ++i) {
//             float a=TAU*i/S;
//             v.push_back(V{{xzr*std::cos(a),y,xzr*std::sin(a)},{1,1,1,1}});
//         }
//     }
//     uint32_t sp=(uint32_t)v.size();
//     v.push_back(V{{0,-0.5f,0},{1,1,1,1}}); // south pole
//     // north cap: reversed fan → GL_CW front=+Y ✓
//     for (uint32_t i=0; i<S; ++i)
//         idx.insert(idx.end(),{I(0),I(1+(i+1)%S),I(1+i)});
//     // side quads: (TL,TR,BR) and (TL,BR,BL) → CW from outside ✓
//     for (uint32_t r=0; r<R-1; ++r) {
//         uint32_t row0=1+r*S, row1=row0+S;
//         for (uint32_t i=0; i<S; ++i) {
//             uint32_t TL=row0+i, TR=row0+(i+1)%S, BR=row1+(i+1)%S, BL=row1+i;
//             idx.insert(idx.end(),{I(TL),I(TR),I(BR), I(TL),I(BR),I(BL)});
//         }
//     }
//     // south cap: normal fan → GL_CW front=-Y ✓
//     uint32_t lr=1+(R-1)*S;
//     for (uint32_t i=0; i<S; ++i)
//         idx.insert(idx.end(),{I(sp),I(lr+i),I(lr+(i+1)%S)});
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── IcoSphere ────────────────────────────────────────────────────────────────

// Mesh MeshCreator::IcoSphere(const Transform &, uint32_t subdivs, GLenum u, bool s) {
//     const float X=0.525731112119f*0.5f, Z=0.850650808352f*0.5f;
//     std::vector<glm::vec3> pos = {
//         {-X,0,Z},{X,0,Z},{-X,0,-Z},{X,0,-Z},
//         {0,Z,X},{0,Z,-X},{0,-Z,X},{0,-Z,-X},
//         {Z,X,0},{-Z,X,0},{Z,-X,0},{-Z,-X,0}
//     };
//     std::vector<std::array<uint32_t,3>> faces = {
//         {1,4,0},{4,9,0},{4,5,9},{8,5,4},{1,8,4},
//         {1,10,8},{10,3,8},{8,3,5},{3,2,5},{3,7,2},
//         {3,10,7},{10,6,7},{6,11,7},{6,0,11},{6,1,0},
//         {10,1,6},{11,0,9},{2,11,9},{5,2,9},{11,2,7}
//     };
//     std::map<uint64_t,uint32_t> cache;
//     auto mid = [&](uint32_t a, uint32_t b) -> uint32_t {
//         uint64_t key = std::min(a,b)*10000ull + std::max(a,b);
//         auto it = cache.find(key);
//         if (it != cache.end()) return it->second;
//         pos.push_back(glm::normalize(pos[a]+pos[b])*0.5f);
//         return cache[key] = (uint32_t)pos.size()-1;
//     };
//     for (uint32_t d=0; d<subdivs; ++d) {
//         std::vector<std::array<uint32_t,3>> nf;
//         for (auto &f : faces) {
//             uint32_t a=mid(f[0],f[1]), b=mid(f[1],f[2]), c=mid(f[2],f[0]);
//             nf.push_back({f[0],a,c}); nf.push_back({f[1],b,a});
//             nf.push_back({f[2],c,b}); nf.push_back({a,b,c});
//         }
//         faces=nf; cache.clear();
//     }
//     std::vector<V> verts; std::vector<I> idx;
//     for (auto &p : pos) verts.push_back(V{{p.x,p.y,p.z},{1,1,1,1}});
//     for (auto &f : faces) idx.insert(idx.end(),{I(f[0]),I(f[1]),I(f[2])});
//     Mesh mesh; mesh();
//     mesh.setVertices(verts, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── CubeSphere ───────────────────────────────────────────────────────────────

// Mesh MeshCreator::CubeSphere(const Transform &, uint32_t segs, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     segs = std::max(1u,segs);
//     std::vector<V> v; std::vector<I> idx;
//     struct Face { glm::vec3 o, ru, rv; };
//     // Each face: origin + u-dir + v-dir, traversed to get correct CW winding
//     std::vector<Face> faces = {
//         {{-0.5f,-0.5f, 0.5f},{1,0,0},{0,1,0}}, // +Z
//         {{ 0.5f,-0.5f,-0.5f},{-1,0,0},{0,1,0}},// -Z
//         {{-0.5f, 0.5f,-0.5f},{1,0,0},{0,0,1}}, // +Y
//         {{-0.5f,-0.5f, 0.5f},{1,0,0},{0,0,-1}},// -Y
//         {{ 0.5f,-0.5f,-0.5f},{0,0,1},{0,1,0}}, // +X
//         {{-0.5f,-0.5f, 0.5f},{0,0,-1},{0,1,0}},// -X
//     };
//     for (auto &f : faces) {
//         uint32_t base=(uint32_t)v.size();
//         for (uint32_t r=0; r<=segs; ++r)
//             for (uint32_t c=0; c<=segs; ++c) {
//                 glm::vec3 p = f.o + f.ru*(c/(float)segs) + f.rv*(r/(float)segs);
//                 p = glm::normalize(p)*0.5f;
//                 v.push_back(V{{p.x,p.y,p.z},{1,1,1,1}});
//             }
//         for (uint32_t r=0; r<segs; ++r)
//             for (uint32_t c=0; c<segs; ++c) {
//                 uint32_t a=base+r*(segs+1)+c;
//                 idx.insert(idx.end(),{I(a),I(a+1),I(a+segs+2), I(a),I(a+segs+2),I(a+segs+1)});
//             }
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Hemisphere ───────────────────────────────────────────────────────────────

// Mesh MeshCreator::Hemisphere(const Transform &, uint32_t R, uint32_t S, bool upper, bool cap, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     R = std::max(1u,R); S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     float ys = upper ? 1.f : -1.f;
//     v.push_back(V{{0,ys*0.5f,0},{1,1,1,1}});
//     for (uint32_t r=1; r<=R; ++r) {
//         float th=(PI/2.f)*r/R, y=0.5f*std::cos(th)*ys, xzr=0.5f*std::sin(th);
//         for (uint32_t i=0; i<S; ++i) {
//             float a=TAU*i/S;
//             v.push_back(V{{xzr*std::cos(a),y,xzr*std::sin(a)},{1,1,1,1}});
//         }
//     }
//     if (upper) {
//         for (uint32_t i=0; i<S; ++i)
//             idx.insert(idx.end(),{I(0),I(1+(i+1)%S),I(1+i)});
//         for (uint32_t r=0; r<R-1; ++r) {
//             uint32_t r0=1+r*S, r1=r0+S;
//             for (uint32_t i=0; i<S; ++i) {
//                 uint32_t TL=r0+i,TR=r0+(i+1)%S,BR=r1+(i+1)%S,BL=r1+i;
//                 idx.insert(idx.end(),{I(TL),I(TR),I(BR), I(TL),I(BR),I(BL)});
//             }
//         }
//     } else {
//         for (uint32_t i=0; i<S; ++i)
//             idx.insert(idx.end(),{I(0),I(1+i),I(1+(i+1)%S)});
//         for (uint32_t r=0; r<R-1; ++r) {
//             uint32_t r0=1+r*S, r1=r0+S;
//             for (uint32_t i=0; i<S; ++i) {
//                 uint32_t TL=r0+i,TR=r0+(i+1)%S,BR=r1+(i+1)%S,BL=r1+i;
//                 idx.insert(idx.end(),{I(BL),I(BR),I(TR), I(BL),I(TR),I(TL)});
//             }
//         }
//     }
//     if (cap) {
//         uint32_t cc=(uint32_t)v.size(), lr=1+(R-1)*S;
//         v.push_back(V{{0,0,0},{1,1,1,1}});
//         if (upper)
//             for (uint32_t i=0; i<S; ++i)
//                 idx.insert(idx.end(),{I(cc),I(lr+i),I(lr+(i+1)%S)});
//         else
//             for (uint32_t i=0; i<S; ++i)
//                 idx.insert(idx.end(),{I(cc),I(lr+(i+1)%S),I(lr+i)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Capsule ──────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Capsule(const Transform &, uint32_t R, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     R = std::max(2u,R); S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     float hr=0.25f; // hemisphere radius; total height: -0.5..+0.5

//     // top hemisphere: pole at y=+0.5, equator at y=+0.25
//     v.push_back(V{{0,0.5f,0},{1,1,1,1}});
//     for (uint32_t r=1; r<=R; ++r) {
//         float th=(PI/2.f)*r/R, y=hr+hr*std::cos(th), xzr=hr*std::sin(th);
//         for (uint32_t i=0; i<S; ++i) { float a=TAU*i/S; v.push_back(V{{xzr*std::cos(a),y,xzr*std::sin(a)},{1,1,1,1}}); }
//     }
//     for (uint32_t i=0; i<S; ++i) idx.insert(idx.end(),{I(0),I(1+(i+1)%S),I(1+i)});
//     for (uint32_t r=0; r<R-1; ++r) {
//         uint32_t r0=1+r*S, r1=r0+S;
//         for (uint32_t i=0; i<S; ++i) {
//             uint32_t TL=r0+i,TR=r0+(i+1)%S,BR=r1+(i+1)%S,BL=r1+i;
//             idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//         }
//     }
//     uint32_t topEq = 1+(R-1)*S; // top equator ring

//     // cylinder: top equator at y=+0.25, bottom equator at y=-0.25
//     uint32_t botEq=(uint32_t)v.size();
//     for (uint32_t i=0; i<S; ++i) { float a=TAU*i/S; v.push_back(V{{hr*std::cos(a),-hr,hr*std::sin(a)},{1,1,1,1}}); }
//     for (uint32_t i=0; i<S; ++i) {
//         uint32_t TL=topEq+i,TR=topEq+(i+1)%S,BR=botEq+(i+1)%S,BL=botEq+i;
//         idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//     }

//     // bottom hemisphere: equator at y=-0.25, pole at y=-0.5
//     uint32_t botHemiStart=(uint32_t)v.size();
//     for (uint32_t r=1; r<R; ++r) {
//         float th=(PI/2.f)*r/R, y=-(hr+hr*std::cos(th)), xzr=hr*std::sin(th);
//         for (uint32_t i=0; i<S; ++i) { float a=TAU*i/S; v.push_back(V{{xzr*std::cos(a),y,xzr*std::sin(a)},{1,1,1,1}}); }
//     }
//     uint32_t sp=(uint32_t)v.size();
//     v.push_back(V{{0,-0.5f,0},{1,1,1,1}});
//     // bottom hemi side quads (inverted row order for outward normals going down)
//     for (uint32_t r=0; r<R-1; ++r) {
//         uint32_t r0 = (r==0) ? botEq : botHemiStart+(r-1)*S;
//         uint32_t r1 = botHemiStart+r*S;
//         for (uint32_t i=0; i<S; ++i) {
//             uint32_t TL=r0+i,TR=r0+(i+1)%S,BR=r1+(i+1)%S,BL=r1+i;
//             idx.insert(idx.end(),{I(BL),I(BR),I(TR),I(BL),I(TR),I(TL)});
//         }
//     }
//     uint32_t lastRow = (R>1) ? botHemiStart+(R-2)*S : botEq;
//     for (uint32_t i=0; i<S; ++i)
//         idx.insert(idx.end(),{I(sp),I(lastRow+i),I(lastRow+(i+1)%S)});

//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Torus ────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Torus(const Transform &, float tr, uint32_t R, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     R = std::max(3u,R); S = std::max(3u,S);
//     float mr = 0.5f - tr;
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t r=0; r<R; ++r) {
//         float phi=TAU*r/R, cp=std::cos(phi), sp2=std::sin(phi);
//         glm::vec3 ctr(mr*cp,0,mr*sp2), out(cp,0,sp2);
//         for (uint32_t i=0; i<S; ++i) {
//             float th=TAU*i/S;
//             glm::vec3 p=ctr+tr*(out*std::cos(th)+glm::vec3(0,1,0)*std::sin(th));
//             v.push_back(V{{p.x,p.y,p.z},{1,1,1,1}});
//         }
//     }
//     for (uint32_t r=0; r<R; ++r) {
//         uint32_t r0=r*S, r1=((r+1)%R)*S;
//         for (uint32_t i=0; i<S; ++i) {
//             uint32_t TL=r0+i, TR=r1+i, BR=r1+(i+1)%S, BL=r0+(i+1)%S;
//             idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//         }
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Tube sweep (shared by BezierTube, Helix) ─────────────────────────────────

// static Mesh SweepTube(const std::vector<glm::vec3> &path, float r, uint32_t sides, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     if (path.size() < 2) return mesh;
//     uint32_t N=(uint32_t)path.size();
//     std::vector<V> v; std::vector<I> idx;
//     glm::vec3 up(0,1,0);
//     for (uint32_t n=0; n<N; ++n) {
//         glm::vec3 t=(n+1<N)?glm::normalize(path[n+1]-path[n]):glm::normalize(path[n]-path[n-1]);
//         glm::vec3 rx=glm::normalize(glm::cross(t, std::abs(t.y)<0.99f?up:glm::vec3(1,0,0)));
//         glm::vec3 ry=glm::cross(rx,t);
//         for (uint32_t i=0; i<sides; ++i) {
//             float a=TAU*i/sides;
//             glm::vec3 p=path[n]+r*(rx*std::cos(a)+ry*std::sin(a));
//             v.push_back(V{{p.x,p.y,p.z},{1,1,1,1}});
//         }
//     }
//     for (uint32_t n=0; n+1<N; ++n) {
//         uint32_t r0=n*sides, r1=(n+1)*sides;
//         for (uint32_t i=0; i<sides; ++i) {
//             uint32_t TL=r0+i,TR=r1+i,BR=r1+(i+1)%sides,BL=r0+(i+1)%sides;
//             idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//         }
//     }
//     // end caps
//     auto cap = [&](uint32_t rb, bool rev) {
//         glm::vec3 ctr{0,0,0};
//         for (uint32_t i=0;i<sides;++i) ctr+=glm::vec3(v[rb+i].position[0],v[rb+i].position[1],v[rb+i].position[2]);
//         ctr/=(float)sides;
//         uint32_t cc=(uint32_t)v.size();
//         v.push_back(V{{ctr.x,ctr.y,ctr.z},{1,1,1,1}});
//         for (uint32_t i=0;i<sides;++i)
//             if(rev) idx.insert(idx.end(),{I(cc),I(rb+(i+1)%sides),I(rb+i)});
//             else    idx.insert(idx.end(),{I(cc),I(rb+i),I(rb+(i+1)%sides)});
//     };
//     cap(0, true);
//     cap((N-1)*sides, false);
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::BezierTube(const Transform &, glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3,
//                               float radius, uint32_t cs, uint32_t ts, GLenum u, bool s) {
//     std::vector<glm::vec3> path;
//     for (uint32_t i=0; i<=cs; ++i) {
//         float t=i/(float)cs, mt=1-t;
//         path.push_back(mt*mt*mt*p0+3*mt*mt*t*p1+3*mt*t*t*p2+t*t*t*p3);
//     }
//     return SweepTube(path, radius, ts, u, s);
// }

// Mesh MeshCreator::Helix(const Transform &, float tr, uint32_t coils, uint32_t rpc, uint32_t ts, GLenum u, bool s) {
//     uint32_t N=coils*rpc+1;
//     float hr=0.4f;
//     std::vector<glm::vec3> path;
//     for (uint32_t i=0; i<N; ++i) {
//         float t=i/(float)(N-1), ang=TAU*coils*t;
//         path.push_back({hr*std::cos(ang), -0.5f+t, hr*std::sin(ang)});
//     }
//     return SweepTube(path, tr, ts, u, s);
// }

// Mesh MeshCreator::Lathe(const Transform &, const std::vector<glm::vec2> &profile, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<glm::vec2> prof = profile;
//     if (prof.empty())
//         prof = {{0.f,-0.5f},{0.3f,-0.3f},{0.4f,0.f},{0.3f,0.3f},{0.f,0.5f}};
//     S = std::max(3u,S);
//     uint32_t P=(uint32_t)prof.size();
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t si=0; si<=S; ++si) {
//         float a=TAU*si/S, c=std::cos(a), sn=std::sin(a);
//         for (uint32_t pi=0; pi<P; ++pi)
//             v.push_back(V{{prof[pi].x*c, prof[pi].y, prof[pi].x*sn},{1,1,1,1}});
//     }
//     for (uint32_t si=0; si<S; ++si)
//         for (uint32_t pi=0; pi+1<P; ++pi) {
//             uint32_t a=si*P+pi, b=si*P+pi+1, c=(si+1)*P+pi+1, d=(si+1)*P+pi;
//             idx.insert(idx.end(),{I(a),I(d),I(c), I(a),I(c),I(b)});
//         }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::Frustum(const Transform &, float fovY, float aspect, float nr, float fr, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     float nt=nr*std::tan(fovY*PI/360.f), nrt=nt*aspect;
//     float ft=fr*std::tan(fovY*PI/360.f), frt=ft*aspect;
//     float sc=1.f/(2.f*ft); nt*=sc; nrt*=sc; ft*=sc; frt*=sc;
//     float nz=nr/fr*0.5f, fz=-0.5f;
//     std::vector<V> v = {
//         V{{-nrt,-nt,nz},{1,1,1,1}},V{{-nrt,nt,nz},{1,1,1,1}},
//         V{{ nrt, nt,nz},{1,1,1,1}},V{{ nrt,-nt,nz},{1,1,1,1}},
//         V{{-frt,-ft,fz},{1,1,1,1}},V{{-frt,ft,fz},{1,1,1,1}},
//         V{{ frt, ft,fz},{1,1,1,1}},V{{ frt,-ft,fz},{1,1,1,1}},
//     };
//     std::vector<I> idx = {
//         0,1,2, 0,2,3,  7,6,5, 7,5,4,
//         0,4,5, 0,5,1,  6,7,3, 6,3,2,
//         0,3,7, 0,7,4,  1,5,6, 1,6,2,
//     };
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Wireframe ─────────────────────────────────────────────────────────────────

// Mesh MeshCreator::WireGrid(const Transform &, uint32_t cols, uint32_t rows, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v; std::vector<I> idx;
//     uint32_t b=0;
//     for (uint32_t r=0; r<=rows; ++r) {
//         float z=r/(float)rows-0.5f;
//         v.push_back(V{{-0.5f,0,z},{1,1,1,1}}); v.push_back(V{{0.5f,0,z},{1,1,1,1}});
//         idx.insert(idx.end(),{I(b),I(b+1)}); b+=2;
//     }
//     for (uint32_t c=0; c<=cols; ++c) {
//         float x=c/(float)cols-0.5f;
//         v.push_back(V{{x,0,-0.5f},{1,1,1,1}}); v.push_back(V{{x,0,0.5f},{1,1,1,1}});
//         idx.insert(idx.end(),{I(b),I(b+1)}); b+=2;
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireAxes(const Transform &, float len, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v = {
//         V{{0,0,0},{1,0,0,1}}, V{{len,0,0},{1,0,0,1}},
//         V{{0,0,0},{0,1,0,1}}, V{{0,len,0},{0,1,0,1}},
//         V{{0,0,0},{0,0,1,1}}, V{{0,0,-len},{0,0,1,1}},
//     };
//     std::vector<I> idx = {0,1, 2,3, 4,5};
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireBox(glm::vec3 mn, glm::vec3 mx, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v = {
//         V{{mn.x,mn.y,mn.z},{1,1,1,1}},V{{mx.x,mn.y,mn.z},{1,1,1,1}},
//         V{{mx.x,mx.y,mn.z},{1,1,1,1}},V{{mn.x,mx.y,mn.z},{1,1,1,1}},
//         V{{mn.x,mn.y,mx.z},{1,1,1,1}},V{{mx.x,mn.y,mx.z},{1,1,1,1}},
//         V{{mx.x,mx.y,mx.z},{1,1,1,1}},V{{mn.x,mx.y,mx.z},{1,1,1,1}},
//     };
//     std::vector<I> idx = {
//         0,1,1,2,2,3,3,0,
//         4,5,5,6,6,7,7,4,
//         0,4,1,5,2,6,3,7
//     };
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireSphere(const Transform &, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(4u,(S/4)*4);
//     std::vector<V> v; std::vector<I> idx;
//     auto circle = [&](auto xf) {
//         uint32_t b=(uint32_t)v.size();
//         for (uint32_t i=0; i<S; ++i) {
//             float a=TAU*i/S;
//             auto p=xf(std::cos(a)*0.5f, std::sin(a)*0.5f);
//             v.push_back(V{{p[0],p[1],p[2]},{1,1,1,1}});
//             idx.insert(idx.end(),{I(b+i),I(b+(i+1)%S)});
//         }
//     };
//     circle([](float a,float b)->std::array<float,3>{ return {a,0,b}; });
//     circle([](float a,float b)->std::array<float,3>{ return {a,b,0}; });
//     circle([](float a,float b)->std::array<float,3>{ return {0,a,b}; });
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireCapsule(const Transform &, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(4u,(S/4)*4);
//     std::vector<V> v; std::vector<I> idx;
//     float hr=0.25f;
//     auto ring = [&](float y, float r) {
//         uint32_t b=(uint32_t)v.size();
//         for (uint32_t i=0; i<S; ++i) {
//             float a=TAU*i/S;
//             v.push_back(V{{r*std::cos(a),y,r*std::sin(a)},{1,1,1,1}});
//             idx.insert(idx.end(),{I(b+i),I(b+(i+1)%S)});
//         }
//     };
//     ring(hr, hr);   // top equator
//     ring(-hr, hr);  // bottom equator
//     // longitude arcs: go from bottom pole, up through bottom equator, up through top equator, to top pole
//     uint32_t numArcs=4;
//     for (uint32_t a=0; a<numArcs; ++a) {
//         float phi=PI*a/numArcs;
//         uint32_t arcPts=S/2+1;
//         uint32_t b=(uint32_t)v.size();
//         // south pole to north pole in one arc
//         for (uint32_t i=0; i<=S; ++i) {
//             // i=0 → south pole, i=S → north pole
//             // i=0..S/4: bottom hemi (y: -0.5 → -0.25), i=S/4..3S/4: cylinder side (y: -0.25 → +0.25), i=3S/4..S: top hemi
//             float t=(float)i/S; // 0..1
//             float y, xzr;
//             if (t < 0.25f) {
//                 float ang=-PI/2.f + t*4*(PI/2.f); // -pi/2 to 0
//                 y = -(hr + hr*std::cos(ang-PI/2.f));
//                 xzr = hr*std::cos(ang);
//                 // actually bottom hemi: pole at -0.5, equator at -0.25
//                 float ang2 = -PI/2.f + (t/0.25f)*(PI/2.f); // -pi/2 to 0
//                 xzr = hr*std::cos(ang2); y = -hr + hr*std::sin(ang2);
//             } else if (t > 0.75f) {
//                 float ang2 = (t-0.75f)/0.25f*(PI/2.f); // 0 to pi/2
//                 xzr = hr*std::cos(ang2); y = hr + hr*std::sin(ang2);
//             } else {
//                 float tt = (t-0.25f)/0.5f; // 0..1 across cylinder
//                 xzr = hr; y = -hr + tt*2*hr;
//             }
//             v.push_back(V{{xzr*std::cos(phi),y,xzr*std::sin(phi)},{1,1,1,1}});
//             if (i>0) idx.insert(idx.end(),{I(b+i-1),I(b+i)});
//         }
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireCylinder(const Transform &, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t i=0; i<S; ++i) {
//         float a=TAU*i/S;
//         uint32_t b=(uint32_t)v.size();
//         v.push_back(V{{0.5f*std::cos(a),-0.5f,0.5f*std::sin(a)},{1,1,1,1}});
//         v.push_back(V{{0.5f*std::cos(a), 0.5f,0.5f*std::sin(a)},{1,1,1,1}});
//         uint32_t nb=2*((i+1)%S);
//         idx.insert(idx.end(),{I(b),I(nb), I(b+1),I(nb+1), I(b),I(b+1)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireTorus(const Transform &, float tr, uint32_t R, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     R = std::max(3u,R); S = std::max(3u,S);
//     float mr=0.5f-tr;
//     std::vector<V> v; std::vector<I> idx;
//     for (uint32_t r=0; r<R; ++r) {
//         float phi=TAU*r/R, cp=std::cos(phi), sp2=std::sin(phi);
//         glm::vec3 ctr(mr*cp,0,mr*sp2), out(cp,0,sp2);
//         for (uint32_t i=0; i<S; ++i) {
//             float th=TAU*i/S;
//             glm::vec3 p=ctr+tr*(out*std::cos(th)+glm::vec3(0,1,0)*std::sin(th));
//             v.push_back(V{{p.x,p.y,p.z},{1,1,1,1}});
//         }
//     }
//     for (uint32_t r=0; r<R; ++r) {
//         uint32_t rn=(r+1)%R;
//         for (uint32_t i=0; i<S; ++i) {
//             idx.insert(idx.end(),{I(r*S+i),I(r*S+(i+1)%S)}); // meridian
//             idx.insert(idx.end(),{I(r*S+i),I(rn*S+i)});       // parallel
//         }
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireFrustum(const Transform &, float fovY, float aspect, float nr, float fr, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     float nt=nr*std::tan(fovY*PI/360.f), nrt=nt*aspect;
//     float ft=fr*std::tan(fovY*PI/360.f), frt=ft*aspect;
//     float sc=1.f/(2.f*ft); nt*=sc; nrt*=sc; ft*=sc; frt*=sc;
//     float nz=nr/fr*0.5f, fz=-0.5f;
//     std::vector<V> v = {
//         V{{-nrt,-nt,nz},{1,1,1,1}},V{{nrt,-nt,nz},{1,1,1,1}},
//         V{{nrt,nt,nz},{1,1,1,1}},V{{-nrt,nt,nz},{1,1,1,1}},
//         V{{-frt,-ft,fz},{1,1,1,1}},V{{frt,-ft,fz},{1,1,1,1}},
//         V{{frt,ft,fz},{1,1,1,1}},V{{-frt,ft,fz},{1,1,1,1}},
//     };
//     std::vector<I> idx = {
//         0,1,1,2,2,3,3,0,
//         4,5,5,6,6,7,7,4,
//         0,4,1,5,2,6,3,7
//     };
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Arrow ─────────────────────────────────────────────────────────────────────

// Mesh MeshCreator::Arrow(const Transform &, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     S = std::max(3u,S);
//     std::vector<V> v; std::vector<I> idx;
//     float sr=0.075f, ty=0.1f, cr=0.2f;

//     // shaft bottom cap (normal fan → GL_CW front=-Y)
//     uint32_t sbc=(uint32_t)v.size(); v.push_back(V{{0,-0.5f,0},{1,1,1,1}});
//     uint32_t sbr=(uint32_t)v.size();
//     for (uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{sr*std::cos(a),-0.5f,sr*std::sin(a)},{1,1,1,1}});}
//     for (uint32_t i=0;i<S;++i) idx.insert(idx.end(),{I(sbc),I(sbr+i),I(sbr+(i+1)%S)});

//     // shaft top ring (no cap)
//     uint32_t str=(uint32_t)v.size();
//     for (uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{sr*std::cos(a),ty,sr*std::sin(a)},{1,1,1,1}});}
//     for (uint32_t i=0;i<S;++i){
//         uint32_t BL=sbr+i,TL=str+i,TR=str+(i+1)%S,BR=sbr+(i+1)%S;
//         idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//     }

//     // cone base ring (no bottom cap, eliminates junction faces)
//     uint32_t cbr=(uint32_t)v.size();
//     for (uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{cr*std::cos(a),ty,cr*std::sin(a)},{1,1,1,1}});}

//     // cone apex + sides (reversed fan)
//     uint32_t apx=(uint32_t)v.size(); v.push_back(V{{0,0.5f,0},{1,1,1,1}});
//     for (uint32_t i=0;i<S;++i)
//         idx.insert(idx.end(),{I(apx),I(cbr+(i+1)%S),I(cbr+i)});

//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::WireArrow(const Transform &, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     uint32_t S=8;
//     std::vector<V> v; std::vector<I> idx;
//     float sr=0.075f, ty=0.1f, cr=0.2f;
//     uint32_t sbr=(uint32_t)v.size();
//     for(uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{sr*std::cos(a),-0.5f,sr*std::sin(a)},{1,1,1,1}});}
//     uint32_t str=(uint32_t)v.size();
//     for(uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{sr*std::cos(a),ty,sr*std::sin(a)},{1,1,1,1}});}
//     uint32_t cbr=(uint32_t)v.size();
//     for(uint32_t i=0;i<S;++i){float a=TAU*i/S;v.push_back(V{{cr*std::cos(a),ty,cr*std::sin(a)},{1,1,1,1}});}
//     uint32_t apx=(uint32_t)v.size(); v.push_back(V{{0,0.5f,0},{1,1,1,1}});
//     for(uint32_t i=0;i<S;++i){
//         idx.insert(idx.end(),{I(sbr+i),I(sbr+(i+1)%S)});
//         idx.insert(idx.end(),{I(str+i),I(str+(i+1)%S)});
//         idx.insert(idx.end(),{I(cbr+i),I(cbr+(i+1)%S)});
//         idx.insert(idx.end(),{I(sbr+i),I(str+i)});
//         idx.insert(idx.end(),{I(cbr+i),I(apx)});
//     }
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// // ── Gizmos ───────────────────────────────────────────────────────────────────
// // Mini-cube index layout:
// // xi=-1,yi=-1,zi=-1=0  xi=-1,yi=-1,zi=+1=1  xi=-1,yi=+1,zi=-1=2  xi=-1,yi=+1,zi=+1=3
// // xi=+1,yi=-1,zi=-1=4  xi=+1,yi=-1,zi=+1=5  xi=+1,yi=+1,zi=-1=6  xi=+1,yi=+1,zi=+1=7
// static const uint32_t CUBE_IDX[] = {
//     0,2,3, 0,3,1,  // -X
//     5,7,6, 5,6,4,  // +X
//     1,5,4, 1,4,0,  // -Y
//     2,6,7, 2,7,3,  // +Y
//     0,4,6, 0,6,2,  // -Z
//     1,3,7, 1,7,5,  // +Z
// };

// static void addMiniCube(std::vector<V> &v, std::vector<I> &idx, glm::vec3 ctr, float hs, glm::vec4 col) {
//     uint32_t b=(uint32_t)v.size();
//     for(int xi=-1;xi<=1;xi+=2)for(int yi=-1;yi<=1;yi+=2)for(int zi=-1;zi<=1;zi+=2)
//         v.push_back(V{{ctr.x+xi*hs, ctr.y+yi*hs, ctr.z+zi*hs},{col.r,col.g,col.b,col.a}});
//     for(auto id : CUBE_IDX) idx.push_back(I(b+id));
// }

// static void addArrow(std::vector<V> &v, std::vector<I> &idx, glm::mat4 rot, glm::vec4 col,
//                      uint32_t S, float scale, bool cubeTip) {
//     float sr=0.04f*scale, ty=0.65f*scale, cr=0.12f*scale, len=scale;
//     auto xf=[&](float x,float y,float z)->glm::vec3{
//         glm::vec4 r=rot*glm::vec4(x,y,z,1.f); return {r.x,r.y,r.z};
//     };
//     // shaft bottom cap (normal fan)
//     uint32_t sbc=(uint32_t)v.size();
//     auto o=xf(0,0,0); v.push_back(V{{o.x,o.y,o.z},{col.r,col.g,col.b,col.a}});
//     uint32_t sbr=(uint32_t)v.size();
//     for(uint32_t i=0;i<S;++i){float a=TAU*i/S;auto p=xf(sr*std::cos(a),0,sr*std::sin(a));v.push_back(V{{p.x,p.y,p.z},{col.r,col.g,col.b,col.a}});}
//     for(uint32_t i=0;i<S;++i) idx.insert(idx.end(),{I(sbc),I(sbr+i),I(sbr+(i+1)%S)});
//     uint32_t str=(uint32_t)v.size();
//     for(uint32_t i=0;i<S;++i){float a=TAU*i/S;auto p=xf(sr*std::cos(a),ty,sr*std::sin(a));v.push_back(V{{p.x,p.y,p.z},{col.r,col.g,col.b,col.a}});}
//     for(uint32_t i=0;i<S;++i){
//         uint32_t BL=sbr+i,TL=str+i,TR=str+(i+1)%S,BR=sbr+(i+1)%S;
//         idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//     }
//     if (cubeTip) {
//         auto ct=xf(0,len,0);
//         addMiniCube(v, idx, {ct.x,ct.y,ct.z}, 0.07f*scale, col);
//     } else {
//         uint32_t cbr=(uint32_t)v.size();
//         for(uint32_t i=0;i<S;++i){float a=TAU*i/S;auto p=xf(cr*std::cos(a),ty,cr*std::sin(a));v.push_back(V{{p.x,p.y,p.z},{col.r,col.g,col.b,col.a}});}
//         uint32_t apx=(uint32_t)v.size();
//         auto ap=xf(0,len,0); v.push_back(V{{ap.x,ap.y,ap.z},{col.r,col.g,col.b,col.a}});
//         for(uint32_t i=0;i<S;++i)
//             idx.insert(idx.end(),{I(apx),I(cbr+(i+1)%S),I(cbr+i)});
//     }
// }

// Mesh MeshCreator::MoveGizmo(float scale, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v; std::vector<I> idx;
//     S = std::max(4u,S);
//     addArrow(v,idx, glm::mat4(1.f),                                      {0,1,0,1}, S, scale, false); // Y green
//     addArrow(v,idx, glm::rotate(glm::mat4(1.f),-PI/2.f,{0,0,1.f}),     {1,0,0,1}, S, scale, false); // X red
//     addArrow(v,idx, glm::rotate(glm::mat4(1.f),-PI/2.f,{1.f,0,0}),     {0,0,1,1}, S, scale, false); // Z blue
//     addMiniCube(v, idx, {0,0,0}, 0.08f*scale, {1,1,1,1});
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::RotateGizmo(float scale, uint32_t R, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     float tr=0.04f*scale, mr=0.5f*scale;
//     std::vector<V> v; std::vector<I> idx;
//     auto addTorus=[&](glm::mat4 rot, glm::vec4 col){
//         uint32_t base=(uint32_t)v.size();
//         for(uint32_t r=0;r<R;++r){
//             float phi=TAU*r/R,cp=std::cos(phi),sp2=std::sin(phi);
//             glm::vec3 ctr(mr*cp,0,mr*sp2),out(cp,0,sp2);
//             for(uint32_t i=0;i<S;++i){
//                 float th=TAU*i/S;
//                 glm::vec3 p=ctr+tr*(out*std::cos(th)+glm::vec3(0,1,0)*std::sin(th));
//                 glm::vec4 rp=rot*glm::vec4(p,1.f);
//                 v.push_back(V{{rp.x,rp.y,rp.z},{col.r,col.g,col.b,col.a}});
//             }
//         }
//         for(uint32_t r=0;r<R;++r){
//             uint32_t r0=base+r*S,r1=base+((r+1)%R)*S;
//             for(uint32_t i=0;i<S;++i){
//                 uint32_t TL=r0+i,TR=r1+i,BR=r1+(i+1)%S,BL=r0+(i+1)%S;
//                 idx.insert(idx.end(),{I(TL),I(TR),I(BR),I(TL),I(BR),I(BL)});
//             }
//         }
//     };
//     addTorus(glm::mat4(1.f),                                      {0,1,0,1}); // Y (XZ plane)
//     addTorus(glm::rotate(glm::mat4(1.f),-PI/2.f,{1.f,0,0}),     {0,0,1,1}); // Z (XY plane)
//     addTorus(glm::rotate(glm::mat4(1.f), PI/2.f,{0,0,1.f}),     {1,0,0,1}); // X (YZ plane)
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }

// Mesh MeshCreator::ScaleGizmo(float scale, uint32_t S, GLenum u, bool s) {
//     Mesh mesh; mesh();
//     std::vector<V> v; std::vector<I> idx;
//     S = std::max(4u,S);
//     addArrow(v,idx, glm::mat4(1.f),                                      {0,1,0,1}, S, scale, true); // Y green
//     addArrow(v,idx, glm::rotate(glm::mat4(1.f),-PI/2.f,{0,0,1.f}),     {1,0,0,1}, S, scale, true); // X red
//     addArrow(v,idx, glm::rotate(glm::mat4(1.f),-PI/2.f,{1.f,0,0}),     {0,0,1,1}, S, scale, true); // Z blue
//     addMiniCube(v, idx, {0,0,0}, 0.08f*scale, {1,1,1,1});
//     mesh.setVertices(v, u, s);
//     mesh.setIndices(idx, u, s);
//     return mesh;
// }