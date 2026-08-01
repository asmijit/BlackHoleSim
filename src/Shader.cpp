#include "Shader.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>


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

bool Shader::load(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::string vertexCode = readFile(vertexPath);
    std::string fragmentCode = readFile(fragmentPath);
    if (vertexCode.empty() || fragmentCode.empty())
    {
        return false;
    }
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char* vertexSource = vertexCode.c_str();

    glShaderSource(vertexShader,
        1,
        &vertexSource, 
        nullptr
    );
    glCompileShader(vertexShader);

    GLint vertexSuccess;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &vertexSuccess);

    if (!vertexSuccess)
    {
        GLint vertexLogLength;
        glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &vertexLogLength);
        std::vector<char> log(vertexLogLength);
        glGetShaderInfoLog(
            vertexShader,
            vertexLogLength,
            nullptr,
            log.data()
        );
        std::cerr << "Vertex shader compilation failed:\n" << log.data() << "\n";
        glDeleteShader(vertexShader);
        return false;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragmentSource = fragmentCode.c_str();

    glShaderSource(fragmentShader,
        1,
        &fragmentSource, 
        nullptr
    );
    glCompileShader(fragmentShader);

    GLint fragmentSuccess;
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &fragmentSuccess);

    if (!fragmentSuccess)
    {
        GLint fragmentLogLength;
        glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &fragmentLogLength);
        std::vector<char> log(fragmentLogLength);
        glGetShaderInfoLog(
            fragmentShader,
            fragmentLogLength,
            nullptr,
            log.data()
        );
        std::cerr << "Fragment shader compilation failed:\n" << log.data() << "\n";
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program); 

    GLint linkSuccess;
    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &linkSuccess
    );
    if (!linkSuccess)
    {
        GLint logLength;
        glGetProgramiv(
            program,
            GL_INFO_LOG_LENGTH,
            &logLength
        );

        std::vector<char> log(logLength);

        glGetProgramInfoLog(
            program,
            logLength,
            nullptr,
            log.data()
        );

        std::cerr << "Program linking failed:\n"
                << log.data()
                << '\n';

        glDeleteProgram(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }
    m_programID = program;
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return true;
}

void Shader::use() const
{
    glUseProgram(m_programID);
}

void Shader::setFloat(const std::string& name, float value) const
{
    GLint location = glGetUniformLocation(m_programID, name.c_str());
    if (location == -1)
    {
        std::cerr << "Warning: uniform '" << name << "' not found in shader program.\n";
        return;
    }
    glUniform1f(location, value);
}

void Shader::setInt(const std::string& name, int value) const
{
    GLint location = glGetUniformLocation(m_programID, name.c_str());
    if (location == -1)
    {
        std::cerr << "Warning: uniform '" << name << "' not found in shader program.\n";
        return;
    }
    glUniform1i(location, value);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    GLint location = glGetUniformLocation(m_programID, name.c_str());
    if (location == -1)
    {
        std::cerr << "Warning: uniform '" << name << "' not found in shader program.\n";
        return;
    }
    glUniform3fv(location, 1, &value[0]);
}

void Shader::setVec2(const std::string& name, const glm::vec2& value) const
{
    GLint location = glGetUniformLocation(m_programID, name.c_str());
    if (location == -1)
    {
        std::cerr << "Warning: uniform '" << name << "' not found in shader program.\n";
        return;
    }
    glUniform2fv(location, 1, &value[0]);
}
