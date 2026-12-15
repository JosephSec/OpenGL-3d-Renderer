#include <Engine/Core.hpp>
using namespace Engine;

#include <System.hpp>

#include <Renderer/Core.hpp>
#include <Renderer/Passes/PostProcess.hpp>
#include <Renderer/Utils/MeshCreator.hpp>
#include <GL/glew.h>

#include <UI/Core.hpp>
#include <UI/Elements/Text.hpp>


Scene Core::scene;

float Core::sceneTime = 0;
bool  Core::paused    = false;
int   Core::speed     = 100;

bool Core::wireframeMode = false;
bool Core::showGizmos    = true;
bool Core::doPost        = false;
bool Core::normalView    = false;
bool Core::uvView        = false;
bool Core::depthView     = false;


UI::Text   *Core::speedText     = nullptr;
UI::Text   *Core::fpsText       = nullptr;
UI::Text   *Core::frameTimeText = nullptr;
UI::Square *Core::topBar        = nullptr;
UI::Square *Core::sidePanel    = nullptr;
float       Core::panelX       = 0.f;
bool        Core::panelVisible = true;
UI::LineGraph Core::fpsGraph(120, 0.0f, 144.0f);



void Core::init() {
  InitUI();
}
static float graphPanelY = 255.f; // updated by init_ui, used in render loop
void Core::InitUI() {
  UI::Core::init(Renderer::Core::window, System::PATH+"/assets/Roboto.ttf");

  const sf::Color C_BG     = { 18,  22,  36, 240};
  const sf::Color C_DIV    = { 42,  60,  90, 180};
  const sf::Color C_SECDIV = { 50,  70, 110, 255};
  const sf::Color C_TITLE  = { 35,  55, 100, 255};
  const sf::Color C_LABEL  = {200, 215, 235, 255};
  const sf::Color C_MUTED  = { 90, 110, 150, 200};
  const sf::Color C_ON     = { 50, 185, 255, 255};
  const sf::Color C_OFF    = { 85,  30,  30, 255};
  const sf::Color C_TOPBAR = { 25,  30,  48, 255};

  const float BAR_H = 28.f;
  const float WIN_W = 220.f;
  const float ROW_H = 30.f;

  // ══════════════════════════════════════════════════════════════════════════
  //  SIDE PANEL
  // ══════════════════════════════════════════════════════════════════════════

  // Each entry is {label, bool* target}. Add or remove rows here; layout
  // recalculates automatically.
  const std::vector<std::pair<std::string, bool*>> toggleRows = {
    { "Wireframe",    &wireframeMode },
    { "Post Process", &doPost        },
    { "Show Gizmos",  &showGizmos    },
    { "Paused",       &paused                      },
    { "Normal View",  &normalView    },
    { "UV View",      &uvView        },
    { "Depth View",   &depthView     },
  };

  const float CONTROLS_START = 26.f;
  const float SB    = CONTROLS_START + static_cast<float>(toggleRows.size()) * ROW_H;
  const float PERF_Y = SB + 44.f;
  const float PS    = PERF_Y + 5.f;
  graphPanelY       = PS + 88.f;  // keep in sync with the graph bg below

  const float panelHeight = graphPanelY + 86.f + 10.f;
  sidePanel = new UI::Square({0.f, BAR_H}, {WIN_W, panelHeight}, C_BG);
  sidePanel->setParent(&UI::Core::baseElement);

  // ── CONTROLS section header ───────────────────────────────────────────────
  UI::Text *ctrlSecHdr = new UI::Text(UI::Core::font, {12.f, 8.f}, {WIN_W - 24.f, 14.f}, "CONTROLS", C_MUTED);
  ctrlSecHdr->setAutoFit(false);
  ctrlSecHdr->setCharacterSize(11);
  ctrlSecHdr->setParent(sidePanel);

  // ── Toggle rows ───────────────────────────────────────────────────────────
  for(int i = 0; i < static_cast<int>(toggleRows.size()); i++) {
    const auto& [label, state] = toggleRows[i];
    const float rowY = CONTROLS_START + static_cast<float>(i) * ROW_H;

    UI::Text *rowText = new UI::Text(UI::Core::font, {12.f, rowY + 5.f}, {WIN_W - 48.f, 20.f}, label, C_LABEL);
    rowText->setAutoFit(false);
    rowText->setCharacterSize(14);
    rowText->setParent(sidePanel);

    UI::ToggleButton *btn = new UI::ToggleButton({12.f, rowY + 5.f}, {20.f, 20.f}, C_ON, C_OFF);
    btn->setParent(sidePanel);
    btn->setAnchorPosition(UI::Allignment::TopRight);
    btn->attachState(state);
    btn->setPressEvent([](UI::Button*) -> bool { return true; });
    btn->setReleaseEvent([](UI::Button*) -> bool { return true; });
    UI::Core::buttons.push_back(btn);

    (new UI::Square({0.f, rowY + ROW_H}, {WIN_W, 1.f}, C_DIV))->setParent(sidePanel);
  }

  // ── LIVE section ──────────────────────────────────────────────────────────
  (new UI::Square({0.f, SB}, {WIN_W, 3.f}, C_SECDIV))->setParent(sidePanel);

  UI::Text *liveHdr = new UI::Text(UI::Core::font, {12.f, SB + 5.f}, {WIN_W - 24.f, 14.f}, "LIVE", C_MUTED);
  liveHdr->setAutoFit(false);
  liveHdr->setCharacterSize(11);
  liveHdr->setParent(sidePanel);

  speedText = new UI::Text(UI::Core::font, {12.f, SB + 22.f}, {WIN_W - 24.f, 22.f}, "Speed:  100%", C_LABEL);
  speedText->setAutoFit(false);
  speedText->setCharacterSize(14);
  speedText->setParent(sidePanel);

  // ── PERFORMANCE section ───────────────────────────────────────────────────
  (new UI::Square({0.f, PERF_Y}, {WIN_W, 5.f}, C_TITLE))->setParent(sidePanel);

  UI::Text *perfSecHdr = new UI::Text(UI::Core::font, {12.f, PS + 3.f}, {WIN_W - 24.f, 14.f}, "PERFORMANCE", C_MUTED);
  perfSecHdr->setAutoFit(false);
  perfSecHdr->setCharacterSize(11);
  perfSecHdr->setParent(sidePanel);

  fpsText = new UI::Text(UI::Core::font, {12.f, PS + 20.f}, {WIN_W - 24.f, 20.f}, "FPS:  --", C_LABEL);
  fpsText->setAutoFit(false);
  fpsText->setCharacterSize(14);
  fpsText->setParent(sidePanel);

  frameTimeText = new UI::Text(UI::Core::font, {12.f, PS + 44.f}, {WIN_W - 24.f, 20.f}, "MS:  --", C_LABEL);
  frameTimeText->setAutoFit(false);
  frameTimeText->setCharacterSize(14);
  frameTimeText->setParent(sidePanel);

  (new UI::Square({0.f, PS + 68.f}, {WIN_W, 2.f}, C_DIV))->setParent(sidePanel);

  UI::Text *graphHdr = new UI::Text(UI::Core::font, {12.f, PS + 72.f}, {WIN_W - 24.f, 14.f}, "FRAME GRAPH", C_MUTED);
  graphHdr->setAutoFit(false);
  graphHdr->setCharacterSize(11);
  graphHdr->setParent(sidePanel);

  (new UI::Square({12.f, graphPanelY}, {WIN_W - 24.f, 86.f}, sf::Color{8, 12, 20, 255}))->setParent(sidePanel);

  fpsGraph.setTimerLength(0.05f);

  // ══════════════════════════════════════════════════════════════════════════
  //  TOP BAR  (created last → renders on top)
  // ══════════════════════════════════════════════════════════════════════════
  topBar = new UI::Square(
    {0.f, 0.f},
    {static_cast<float>(UI::Core::windowSize.x), BAR_H},
    C_TOPBAR
  );
  topBar->setParent(&UI::Core::baseElement);

  (new UI::Square({0.f, BAR_H - 1.f}, {9999.f, 1.f}, C_SECDIV))->setParent(topBar);

  UI::Text *barBrand = new UI::Text(UI::Core::font, {10.f, 0.f}, {70.f, BAR_H}, "ENGINE", C_ON);
  barBrand->setAutoFit(false);
  barBrand->setCharacterSize(13);
  barBrand->setAllignment(UI::Allignment::MiddleLeft);
  barBrand->setParent(topBar);

  UI::ToggleButton *barPanelBtn = new UI::ToggleButton({90.f, 4.f}, {20.f, 20.f}, C_ON, sf::Color{30, 38, 60, 255});
  barPanelBtn->setParent(topBar);
  barPanelBtn->attachState(&panelVisible);

  UI::Text *barPanelLbl = new UI::Text(UI::Core::font, {114.f, 0.f}, {60.f, BAR_H}, "Panel", C_LABEL);
  barPanelLbl->setAutoFit(false);
  barPanelLbl->setCharacterSize(13);
  barPanelLbl->setAllignment(UI::Allignment::MiddleLeft);
  barPanelLbl->setParent(topBar);

  UI::PushButton *barPanelWide = UI::Core::CreateButton<UI::PushButton>(
    sf::Vector2f{88.f, 2.f}, sf::Vector2f{90.f, 24.f}, sf::Color{0, 0, 0, 0});
  barPanelWide->setParent(topBar);
  barPanelWide->setPressEvent([](UI::Button*) -> bool {
    panelVisible = !panelVisible;
    return true;
  });
  barPanelWide->setReleaseEvent([](UI::Button*) -> bool { return true; });
  UI::Core::buttons.push_back(barPanelWide);
}

void Core::update(float _dt) {
  UpdateUI(_dt);
}
void Core::UpdateUI(float _dt) {
  UI::Core::update(_dt);

  static int renderMode = 0;
  static bool* renderModes[3] = {&Engine::Core::normalView, &Engine::Core::uvView, &Engine::Core::depthView};

  int nextMode = 0;
  for(int i = 0; i < 3; i++) {
    if((*renderModes[i]) == false || (i + 1) == renderMode) continue;

    nextMode = i + 1;
    break;
  }

  if(nextMode == 0 && renderMode > 0 && (*renderModes[renderMode - 1])) nextMode = renderMode;

  if(nextMode != renderMode) {
    renderMode = nextMode;
    for(int i = 0; i < 3; i++) (*renderModes[i]) = ((i + 1) == renderMode);
  }

  Renderer::PostProcess::SetRenderMode(static_cast<Renderer::RenderMode>(renderMode));
  Renderer::PostProcess::SetActive(Engine::Core::doPost);

  const float fps = (System::deltaTime > 0.0f) ? (1.0f / System::deltaTime) : 0.0f;
  if(speedText)     speedText->setString("Speed:  " + std::to_string(speed) + "%");
  if(fpsText)       fpsText->setString("FPS:  " + std::to_string(static_cast<int>(fps)));
  if(frameTimeText) {
    char buf[32];
    snprintf(buf, sizeof(buf), "MS:  %.2f", System::deltaTime * 1000.0f);
    frameTimeText->setString(buf);
  }
  if(topBar) topBar->setSize({static_cast<float>(UI::Core::windowSize.x), 28.f});
  fpsGraph.update(fps, System::deltaTime);

  // Slide panel animation
  const float targetX = panelVisible ? 0.f : -220.f;
  panelX += (targetX - panelX) * std::min(1.f, System::deltaTime * 12.f);
  if(sidePanel) sidePanel->setPosition({panelX, 28.f});
}

void Core::draw() {}
void Core::DrawUI() {
  // Draw performance graph — PS=167, graph bg at PS+88=255
  if(sidePanel != nullptr && panelX > -219.f) {
    const sf::Vector2f pos = sidePanel->getLocalPosition();
    fpsGraph.draw(sf::FloatRect{{pos.x + 12.f, pos.y + graphPanelY}, {196.f, 86.f}},
        sf::Color{50, 185, 255, 180});
  }
}


void Core::end() {
  Renderer::Core::end();
  UI::Core::end();
}


void Core::ToggleWireframeMode() {
  wireframeMode = !wireframeMode;
  glPolygonMode(GL_FRONT_AND_BACK, wireframeMode? GL_LINE : GL_FILL);
}

void Core::BeginWorldRender() {
  glEnable(GL_DEPTH_TEST);
  glDepthMask(GL_TRUE);
  glDepthFunc(GL_LESS);

  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glFrontFace(GL_CW);
  glDisable(GL_BLEND);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glPolygonMode(GL_FRONT_AND_BACK, wireframeMode? GL_LINE : GL_FILL);
}
void Core::BeginUIRender() {
  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glUseProgram(0);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

  Renderer::Core::window->pushGLStates();
}
