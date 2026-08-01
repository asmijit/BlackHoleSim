#pragma once

#include <glm/vec3.hpp>

class Camera
{
public:
    Camera();
    const glm::vec3& position() const;
    float verticalFov() const;

private:
    glm::vec3 m_position;
    glm::vec3 m_forward;
    glm::vec3 m_up;

    float m_verticalFov;
};