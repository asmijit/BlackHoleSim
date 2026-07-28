#pragma once
#include <string>

#include <glad/glad.h>

class Shader
{
public:
    bool load(const std::string& vertexPath, const std::string& fragmentPath); 
    void use() const;
private:
    GLuint m_programID{};
    std::string readFile(const std::string& path) const;
};