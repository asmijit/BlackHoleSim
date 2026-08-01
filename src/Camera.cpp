#include "Camera.hpp"

Camera::Camera()
    : m_position(0.0f, 0.0f, 3.0f)
    , m_forward(0.0f, 0.0f, -1.0f)
    , m_up(0.0f, 1.0f, 0.0f)
    , m_verticalFov(45.0f)
{
}

const glm::vec3& Camera::position() const
{
    return m_position;
}

float Camera::verticalFov() const
{
    return m_verticalFov;
}