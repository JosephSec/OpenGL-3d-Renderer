#include <Renderer/Core.hpp>
using namespace Renderer;

#include <Renderer/Passes/PostProcess.hpp>
#include <Renderer/Core/Skybox.hpp>

#include <Renderer/Hardware/GPU.hpp>
#include <Renderer/Hardware/Monitor.hpp>

#include <string>
#include <windows.h>


sf::RenderWindow *Core::window;
glm::ivec2 Core::windowSize;

//private
bool Core::s_borderless = false;
Texture Core::s_fallbackTex;
//private


void Core::init(bool _enableVSync) {
  window = new sf::RenderWindow(sf::VideoMode({800,600}), "3D Rendering Library");
  window->setVerticalSyncEnabled(_enableVSync);
  windowSize = glm::ivec2{window->getSize().x, window->getSize().y};

  glewInit();

  GPU::VRAMCapacity = GPU::GetVRAMCapacity();
  GPU::VRAMInUse = 0;

  Monitor::RefreshRate = Monitor::GetCurrentMonitorRefreshRate();

  glEnable(GL_CULL_FACE);
  glFrontFace(GL_CW);
  glCullFace(GL_BACK);
  
  s_fallbackTex = Renderer::Texture({1,1}, GL_RGBA8, 1);
  std::vector<float> pixels = {1,1,1,1};
  s_fallbackTex.uploadImage(pixels.data(), GL_RGBA, GL_FLOAT, 0);
  s_fallbackTex.bindUnit(10);
}
void Core::initPost(const std::string &_postProcessShader) {
  PostProcess::init(windowSize, std::make_shared<Shader>(_postProcessShader));
}
void Core::initSkybox(const std::string &_skyboxShader) {
  Skybox::shader = std::make_shared<Shader>(_skyboxShader);
}

void Core::UpdateWindowSize() {
  windowSize = glm::vec2{window->getSize().x, window->getSize().y};

  window->setView(sf::View(sf::FloatRect{{0,0}, {static_cast<float>(windowSize.x),static_cast<float>(windowSize.y)}}));

  glViewport(0,0, windowSize.x,windowSize.y);

  PostProcess::resize(Core::windowSize);
}
void Core::ToggleBorderlessFullscreen() {
  static LONG_PTR prevStyle = 0;
  static RECT     prevRect{};

  HWND hwnd = window->getNativeHandle();

  if(!s_borderless) {
    // Save current state
    prevStyle = GetWindowLongPtr(hwnd, GWL_STYLE);
    GetWindowRect(hwnd, &prevRect);

    // Go borderless on the monitor the window is currently on
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    GetMonitorInfo(mon, &mi);

    SetWindowLongPtr(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    SetWindowPos(hwnd, HWND_TOP,
                 mi.rcMonitor.left, mi.rcMonitor.top,
                 mi.rcMonitor.right - mi.rcMonitor.left,
                 mi.rcMonitor.bottom - mi.rcMonitor.top,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
  }
  else {
    // Restore
    SetWindowLongPtr(hwnd, GWL_STYLE, prevStyle);
    SetWindowPos(hwnd, HWND_NOTOPMOST,
                 prevRect.left, prevRect.top,
                 prevRect.right - prevRect.left,
                 prevRect.bottom - prevRect.top,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
  }

  s_borderless = !s_borderless;
}

void Core::clear() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Core::display() {
  window->display();
}

void Core::end() {
  PostProcess::end();

  window->close();
  delete window;
}
