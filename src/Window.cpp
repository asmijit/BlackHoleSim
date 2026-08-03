#include "Window.hpp"
#include <glad/glad.h>
#include <iostream>

Window::Window(int width, int height)
    : m_width(width), m_height(height)
{
    std::cout<<"Window constructor called...\n";
}

bool Window::create()
{
    std::cout<<"Creating window...\n";
    
    if(!glfwInit())
    {
        std::cout<<"Failed to initialize GLFW...\n";
        return false;
    }

    m_window = glfwCreateWindow(
        m_width,
        m_height,
        "Black Hole Simulator",
        nullptr,
        nullptr
    );
    
    if (!m_window)
    {
        std::cout << "Failed to create window.\n";
        m_window = nullptr;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD.\n";

        glfwDestroyWindow(m_window);
        m_window = nullptr;
        glfwTerminate();

        return false;
    }

    int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(
        m_window,
        &framebufferWidth,
        &framebufferHeight
    );

    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight
    );

    glfwSetFramebufferSizeCallback(
        m_window,
        [](GLFWwindow*, int width, int height)
        {
            glViewport(0, 0, width, height);
        }
    );

    return true;
}

void Window::destroy()
{
    std::cout<<"Destroying window...\n";


    if (m_window)
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();

    std::cout << "Window destroyed.\n";

}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

void Window::update()
{

    glfwSwapBuffers(m_window);
    glfwPollEvents();

}

int Window::width() const
{
    return m_width;
}

int Window::height() const
{
    return m_height;
}

int Window::framebufferWidth() const
{
    int width;
    int height;
    glfwGetFramebufferSize(m_window, &width, &height);
    return width;
}

int Window::framebufferHeight() const
{
    int width;
    int height;
    glfwGetFramebufferSize(m_window, &width, &height);
    return height;
}

GLFWwindow* Window::nativeHandle() const
{
    return m_window;
}
