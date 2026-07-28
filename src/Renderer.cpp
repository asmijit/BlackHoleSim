#include "Renderer.hpp"

namespace
{
constexpr GLsizei TriangleVertexCount = 3;
}

bool Renderer::initialize()
{
    constexpr float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f,
    };

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    if (!m_shader.load("shaders/triangle.vert", "shaders/triangle.frag"))
    {
        return false;
    }

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * static_cast<GLsizei>(sizeof(float)),
        nullptr
    );
    glEnableVertexAttribArray(0);

    return true;
}

void Renderer::render()
{
    glClearColor(0.1f, 0.15f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    m_shader.use();
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, TriangleVertexCount);
}
