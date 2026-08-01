#pragma once
#include "Renderer.hpp"
#include "Scene.hpp"
#include "Window.hpp"

class Application
{
private:
    Window m_window;
    Renderer m_renderer;
    Scene m_scene;

    void updateScene(float deltaTime);

public:
    int run();
};
