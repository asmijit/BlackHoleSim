#include "Application.hpp"
#include <iostream>

int Application::run()
{
    std::cout<<"Black Hole Simulator starting..."<<"\n";
    std::cout << "Controls: Arrow keys orbit, Q/E zoom, R reset, Escape quit.\n";
    if (!m_window.create())
    {
        std::cerr << "Failed to create the application window.\n";
        return 1;
    }

    if (!m_renderer.initialize())
    {
        std::cerr << "Failed to initialize renderer.\n";
        m_window.destroy();
        return 1;
    }

    float previousTime = static_cast<float>(glfwGetTime());

    while(!m_window.shouldClose())
    {
        const float currentTime = static_cast<float>(glfwGetTime());
        const float deltaTime = currentTime - previousTime;
        previousTime = currentTime;

        updateScene(deltaTime);
        m_renderer.render(
            m_scene,
            m_window.framebufferWidth(),
            m_window.framebufferHeight()
        );
        m_window.update();
    }

    std::cout<<"Application is shutting down..."<<"\n";
    m_window.destroy();
    return 0;
}

void Application::updateScene(float deltaTime)
{
    GLFWwindow* window = m_window.nativeHandle();
    const float orbitSpeed = 55.0f * deltaTime;
    const float zoomSpeed = 4.0f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        m_scene.camera.orbit(-orbitSpeed, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        m_scene.camera.orbit(orbitSpeed, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        m_scene.camera.orbit(0.0f, orbitSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        m_scene.camera.orbit(0.0f, -orbitSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        m_scene.camera.zoom(-zoomSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        m_scene.camera.zoom(zoomSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {
        m_scene.camera.reset();
    }
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
