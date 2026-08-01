#include "Renderer.hpp"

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
