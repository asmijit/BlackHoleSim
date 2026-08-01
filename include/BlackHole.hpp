#pragma once

#include <glm/vec3.hpp>

struct BlackHole
{
    glm::vec3 position{0.0f};

    float mass{1.0f};

    // Schwarzschild radius (normalized units)
    float eventHorizonRadius{2.0f};

    // Radius at which we stop integrating
    float influenceRadius{100.0f};
};