#pragma once

#include "Mesh.hpp"
#include "Shader.hpp"

class Renderer
{
public:
    bool initialize();
    void render();

private:
    Mesh m_triangle;
    Shader m_shader;
};
