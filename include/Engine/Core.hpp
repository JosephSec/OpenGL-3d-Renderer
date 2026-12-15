#pragma once

#include <Engine/Core/Scene.hpp>

#include <UI/Elements/Square.hpp>
#include <UI/Elements/Text.hpp>
#include <UI/Graph.hpp>


namespace Engine {
  class Core {
  public:
    static Scene scene;

    static float sceneTime;
    static bool paused;
    static int speed; //percentage (0 - 100)

    static bool wireframeMode;
    static bool showGizmos;
    static bool doPost;
    static bool normalView;
    static bool uvView;
    static bool depthView;
    

    static UI::Text   *speedText;
    static UI::Text   *fpsText;
    static UI::Text   *frameTimeText;
    static UI::Square *topBar;
    static UI::Square *sidePanel;
    static float       panelX;
    static bool        panelVisible;
    static UI::LineGraph fpsGraph;


    static void init();
    static void InitUI();

    static void update(float _dt);
    static void UpdateUI(float _dt);

    static void draw();
    static void DrawUI();

    static void end();


    static void ToggleWireframeMode();

    static void BeginWorldRender();
    static void BeginUIRender();
  };
}