#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>

class Shader
{
public:
    bool load(const std::string& vertexPath, const std::string& fragmentPath); 
    void use() const;
    void setFloat(const std::string& name, float value) const;
    void setInt(const std::string& name, int value) const;
    void setVec3(const std::string& name,
                const glm::vec3& value) const;
    void setVec2(const std::string& name,
             const glm::vec2& value) const;
             
private:
    GLuint m_programID{};
    std::string readFile(const std::string& path) const;
};
