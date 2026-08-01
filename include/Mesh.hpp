#pragma once

#include <glad/glad.h>

class Mesh
{
private:
    GLuint m_vao{};
    GLuint m_vbo{};
    GLsizei m_vertexCount{};
    int m_width{};
    int m_height{};
public:
    bool create();
    void draw() const;
    void destroy();
};
