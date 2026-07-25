#pragma once
#include <string>

class Shader
{
public:
    bool load(const std::string& vertexPath, const std::string& fragmentPath); 
    void use() const;
private:
    unsigned int m_programID{};
    std::string readFile(const std::string& path) const;
};