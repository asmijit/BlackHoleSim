#pragma once

#include "Shader.hpp"

class Renderer
{
public:
    bool initialize();
    void render();

private:
    GLuint m_vao{};
    GLuint m_vbo{};
    Shader m_shader;
};
