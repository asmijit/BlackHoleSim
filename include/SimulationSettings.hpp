#pragma once

struct SimulationSettings
{
    float gravitationalConstant{1.0f};
    float speedOfLight{1.0f};

    float stepSize{0.02f};
    int maxSteps{500};
};
