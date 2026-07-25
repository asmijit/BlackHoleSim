#include "Window.hpp"
#include <iostream>


Window::Window()
{
    std::cout<<"Window constructor called...\n";
}
void Window::create()
{
    std::cout<<"Creating window...\n";
    
    if(!glfwInit())
    {
        std::cout<<"Failed to initialize GLFW...\n";
        return;
    }

    m_window = glfwCreateWindow(800, 600, "Black Hole Simulator", nullptr, nullptr);
    
    if (!m_window)
    {
        std::cout << "Failed to create window.\n";
        glfwTerminate();
        m_window = nullptr;
        return;
    }

    glfwMakeContextCurrent(m_window);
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