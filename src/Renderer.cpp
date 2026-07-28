#include "Renderer.hpp"

bool Renderer::initialize()
{
    if (!m_shader.load("shaders/triangle.vert", "shaders/triangle.frag"))
    {
        return false;
    }

    return m_triangle.create();
}

void Renderer::render()
{
    glClearColor(0.1f, 0.15f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    m_shader.use();
    m_triangle.draw();
}
