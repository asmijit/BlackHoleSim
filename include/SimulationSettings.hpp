#pragma once

struct SimulationSettings
{
    float gravitationalConstant{1.0f};

    float stepSize{0.02f};

    int maxSteps{500};

    // Integration parameter
    float gravityStrength{0.3f};
};