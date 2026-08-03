#include "Application.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>

Application::Application(BenchmarkOptions benchmark)
    : m_window(
        benchmark.enabled ? benchmark.width : 800,
        benchmark.enabled ? benchmark.height : 600
    ),
      m_benchmark(benchmark)
{
}

int Application::run()
{
    std::cout<<"Black Hole Simulator starting..."<<"\n";
    std::cout << "Controls: Arrow keys orbit, Q/E zoom, R reset, Escape quit.\n";
    if (!m_window.create())
    {
        std::cerr << "Failed to create the application window.\n";
        return 1;
    }

    if (!m_renderer.initialize())
    {
        std::cerr << "Failed to initialize renderer.\n";
        m_window.destroy();
        return 1;
    }

    if (m_benchmark.enabled)
    {
        return runBenchmark();
    }

    float previousTime = static_cast<float>(glfwGetTime());

    while(!m_window.shouldClose())
    {
        const float currentTime = static_cast<float>(glfwGetTime());
        const float deltaTime = currentTime - previousTime;
        previousTime = currentTime;

        updateScene(deltaTime);
        m_renderer.render(
            m_scene,
            m_window.framebufferWidth(),
            m_window.framebufferHeight()
        );
        m_window.update();
    }

    std::cout<<"Application is shutting down..."<<"\n";
    m_window.destroy();
    return 0;
}

int Application::runBenchmark()
{
    glfwSwapInterval(0);
    m_scene.camera.reset();

    const int framebufferWidth = m_window.framebufferWidth();
    const int framebufferHeight = m_window.framebufferHeight();
    if (framebufferWidth <= 0 || framebufferHeight <= 0)
    {
        std::cerr << "Benchmark failed: framebuffer has invalid dimensions.\n";
        m_window.destroy();
        return 1;
    }

    for (int frame = 0; frame < m_benchmark.warmupFrames; ++frame)
    {
        m_renderer.render(m_scene, framebufferWidth, framebufferHeight);
        m_window.update();
    }

    std::vector<GLuint> queries(
        static_cast<std::size_t>(m_benchmark.measuredFrames)
    );
    glGenQueries(static_cast<GLsizei>(queries.size()), queries.data());

    for (const GLuint query : queries)
    {
        glBeginQuery(GL_TIME_ELAPSED, query);
        m_renderer.render(m_scene, framebufferWidth, framebufferHeight);
        glEndQuery(GL_TIME_ELAPSED);
        m_window.update();
    }

    std::vector<double> frameTimesMs;
    frameTimesMs.reserve(queries.size());
    for (const GLuint query : queries)
    {
        GLuint64 nanoseconds{};
        glGetQueryObjectui64v(query, GL_QUERY_RESULT, &nanoseconds);
        frameTimesMs.push_back(static_cast<double>(nanoseconds) / 1'000'000.0);
    }
    glDeleteQueries(static_cast<GLsizei>(queries.size()), queries.data());

    const double averageSteps = m_renderer.measureAverageRaySteps(
        m_scene, framebufferWidth, framebufferHeight
    );
    m_window.update();

    std::sort(frameTimesMs.begin(), frameTimesMs.end());
    const double meanMs = std::accumulate(
        frameTimesMs.begin(), frameTimesMs.end(), 0.0
    ) / static_cast<double>(frameTimesMs.size());
    const std::size_t medianIndex = frameTimesMs.size() / 2;
    const std::size_t p95Index =
        (frameTimesMs.size() * 95U + 99U) / 100U - 1U;

    const auto* renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    const auto* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Benchmark configuration: " << framebufferWidth << 'x'
              << framebufferHeight << ", " << m_scene.simulation.maxSteps
              << "-step maximum, " << m_benchmark.warmupFrames << " warmup frames, "
              << m_benchmark.measuredFrames << " timed frames.\n";
    std::cout << "OpenGL renderer: " << (renderer != nullptr ? renderer : "unknown")
              << "\nOpenGL version: " << (version != nullptr ? version : "unknown")
              << '\n';
    std::cout << "Sustained mean GPU render time: " << meanMs << " ms\n";
    std::cout << "Median GPU render time: " << frameTimesMs[medianIndex] << " ms\n";
    std::cout << "P95 GPU render time: " << frameTimesMs[p95Index] << " ms\n";
    std::cout << "Average executed steps per ray: " << averageSteps << '\n';
    std::cout << "Note: GPU timing excludes buffer swaps; step statistics are collected "
              << "in a separate, untimed instrumented frame.\n";

    m_window.destroy();
    return 0;
}

void Application::updateScene(float deltaTime)
{
    GLFWwindow* window = m_window.nativeHandle();
    const float orbitSpeed = 55.0f * deltaTime;
    const float zoomSpeed = 4.0f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        m_scene.camera.orbit(-orbitSpeed, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        m_scene.camera.orbit(orbitSpeed, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        m_scene.camera.orbit(0.0f, orbitSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        m_scene.camera.orbit(0.0f, -orbitSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        m_scene.camera.zoom(-zoomSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        m_scene.camera.zoom(zoomSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {
        m_scene.camera.reset();
    }
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
