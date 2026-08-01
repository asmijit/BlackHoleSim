#pragma once

#include "Camera.hpp"
#include "BlackHole.hpp"
#include "SimulationSettings.hpp"

struct Scene
{
    Camera camera;
    BlackHole blackHole;
    SimulationSettings simulation;
};