#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class Window
{
private:
    GLFWwindow* m_window{};
public:
    Window();

    void create();
    void destroy();
    bool shouldClose() const;
    void update();
};