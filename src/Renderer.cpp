#include "Renderer.hpp"

#include <cstdint>
#include <numeric>
#include <vector>

bool Renderer::initialize()
{
    if (!m_shader.load("shaders/triangle.vert", "shaders/triangle.frag"))
    {
        return false;
    }

    return m_triangle.create();
}

void Renderer::uploadCamera(const Scene& scene, int width, int height)
{
    m_shader.setVec3(
        "uCameraPosition",
        scene.camera.position()
    );
    m_shader.setVec3(
        "uCameraForward",
        scene.camera.forward()
    );
    m_shader.setVec3(
        "uCameraRight",
        scene.camera.right()
    );
    m_shader.setVec3(
        "uCameraUp",
        scene.camera.up()
    );

    m_shader.setVec2(
        "uResolution",
        glm::vec2(
            static_cast<float>(width),
            static_cast<float>(height)
        )
    );
    m_shader.setFloat(
        "uVerticalFov",
        scene.camera.verticalFov()
    );
}

void Renderer::uploadSimulation(const Scene& scene)
{
    m_shader.setFloat(
        "uGravitationalConstant",
        scene.simulation.gravitationalConstant
    );
    m_shader.setFloat(
        "uStepSize",
        scene.simulation.stepSize
    );
    m_shader.setFloat(
        "uGravityStrength",
        scene.simulation.gravityStrength
    );
    m_shader.setInt(
        "uMaxSteps",
        scene.simulation.maxSteps
    );
}

void Renderer::render(const Scene& scene, int width, int height)
{
    glClearColor(0.1f, 0.15f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    m_shader.use();

    uploadCamera(scene, width, height);
    uploadSimulation(scene);
    uploadBlackHole(scene);

    m_triangle.draw();
}

double Renderer::measureAverageRaySteps(const Scene& scene, int width, int height)
{
    if (width <= 0 || height <= 0)
    {
        return 0.0;
    }

    const std::size_t rayCount =
        static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    std::vector<GLuint> raySteps(rayCount);

    GLuint stepBuffer{};
    glGenBuffers(1, &stepBuffer);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, stepBuffer);
    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        static_cast<GLsizeiptr>(raySteps.size() * sizeof(GLuint)),
        nullptr,
        GL_STREAM_READ
    );
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, stepBuffer);

    m_shader.use();
    m_shader.setInt("uCollectStepStats", 1);
    render(scene, width, height);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    glGetBufferSubData(
        GL_SHADER_STORAGE_BUFFER,
        0,
        static_cast<GLsizeiptr>(raySteps.size() * sizeof(GLuint)),
        raySteps.data()
    );

    m_shader.use();
    m_shader.setInt("uCollectStepStats", 0);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, 0);
    glDeleteBuffers(1, &stepBuffer);

    const std::uint64_t totalSteps = std::accumulate(
        raySteps.begin(), raySteps.end(), std::uint64_t{0}
    );
    return static_cast<double>(totalSteps) / static_cast<double>(rayCount);
}

void Renderer::uploadBlackHole(const Scene& scene)
{
    m_shader.setVec3(
        "uBlackHolePosition",
        scene.blackHole.position
    );
    m_shader.setFloat(
        "uBlackHoleMass",
        scene.blackHole.mass
    );
    m_shader.setFloat(
        "uEventHorizonRadius",
        scene.blackHole.eventHorizonRadius
    );
    m_shader.setFloat(
        "uInfluenceRadius",
        scene.blackHole.influenceRadius
    );
    m_shader.setFloat(
        "uDiskInnerRadius",
        scene.blackHole.diskInnerRadius
    );
    m_shader.setFloat(
        "uDiskOuterRadius",
        scene.blackHole.diskOuterRadius
    );
    m_shader.setFloat(
        "uDiskHalfThickness",
        scene.blackHole.diskHalfThickness
    );
}
