#pragma once

#include <glm/vec3.hpp>

struct BlackHole
{
    glm::vec3 position{0.0f};
    float mass{1.0f};
    float eventHorizonRadius{1.0f};
    float influenceRadius{12.0f};

    float diskInnerRadius{1.15f};
    float diskOuterRadius{3.25f};
    float diskHalfThickness{0.035f};
};
