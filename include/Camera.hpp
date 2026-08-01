#pragma once

#include <glm/vec3.hpp>

class Camera
{
public:
    Camera();
    const glm::vec3& position() const;
    const glm::vec3& forward() const;
    const glm::vec3& right() const;
    const glm::vec3& up() const;
    float verticalFov() const;

    void orbit(float yawDelta, float pitchDelta);
    void zoom(float amount);
    void reset();

private:
    void updateBasis();

    glm::vec3 m_position;
    glm::vec3 m_forward;
    glm::vec3 m_right;
    glm::vec3 m_up;

    float m_verticalFov{45.0f};
    float m_yaw{-90.0f};
    float m_pitch{12.0f};
    float m_distance{6.0f};
};
