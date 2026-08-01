#include "Camera.hpp"

#include <algorithm>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

Camera::Camera()
{
    updateBasis();
}

const glm::vec3& Camera::position() const
{
    return m_position;
}

const glm::vec3& Camera::forward() const
{
    return m_forward;
}

const glm::vec3& Camera::right() const
{
    return m_right;
}

const glm::vec3& Camera::up() const
{
    return m_up;
}

float Camera::verticalFov() const
{
    return m_verticalFov;
}

void Camera::orbit(float yawDelta, float pitchDelta)
{
    m_yaw += yawDelta;
    m_pitch = std::clamp(m_pitch + pitchDelta, -85.0f, 85.0f);
    updateBasis();
}

void Camera::zoom(float amount)
{
    m_distance = std::clamp(m_distance + amount, 2.2f, 20.0f);
    updateBasis();
}

void Camera::reset()
{
    m_yaw = -90.0f;
    m_pitch = 12.0f;
    m_distance = 6.0f;
    updateBasis();
}

void Camera::updateBasis()
{
    const float yaw = glm::radians(m_yaw);
    const float pitch = glm::radians(m_pitch);

    m_position = m_distance * glm::vec3(
        glm::cos(pitch) * glm::cos(yaw),
        glm::sin(pitch),
        glm::cos(pitch) * glm::sin(yaw)
    );
    m_forward = glm::normalize(-m_position);
    m_right = glm::normalize(glm::cross(m_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    m_up = glm::normalize(glm::cross(m_right, m_forward));
}
