#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class Window
{
private:
    GLFWwindow* m_window{};
    int m_width{800};
    int m_height{600};

public:
    explicit Window(int width = 800, int height = 600);

    bool create();
    void destroy();
    bool shouldClose() const;
    void update();
    int width() const;
    int height() const;
    int framebufferWidth() const;
    int framebufferHeight() const;
    GLFWwindow* nativeHandle() const;
};
