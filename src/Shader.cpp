#include "Shader.hpp"
#include <iostream>
#include <sstream>

std::string Shader::readFile(const std::string& path) const
{
    std::ifstream file(path);
    if (!file)
    {
        std::cerr << "Failed to open file: " << path << "\n";
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}