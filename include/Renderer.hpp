#pragma once

#include "Mesh.hpp"
#include "Scene.hpp"
#include "Shader.hpp"
#include <glm/vec3.hpp>

class Renderer
{
public:
    bool initialize();
    void render(const Scene& scene, int width, int height);
    double measureAverageRaySteps(const Scene& scene, int width, int height);

private:
    void uploadCamera(const Scene& scene, int width, int height);
    void uploadSimulation(const Scene& scene);
    void uploadBlackHole(const Scene& scene);

    Mesh m_triangle;
    Shader m_shader;
};
