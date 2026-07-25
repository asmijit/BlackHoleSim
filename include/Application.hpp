#pragma once
#include "Renderer.hpp"
#include "Window.hpp"

class Application
{
private:
    Window m_window;
    Renderer m_renderer;
public:
    int run();
};