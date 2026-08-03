#pragma once
#include "Renderer.hpp"
#include "Scene.hpp"
#include "Window.hpp"

struct BenchmarkOptions
{
    bool enabled{false};
    int width{1920};
    int height{1080};
    int warmupFrames{120};
    int measuredFrames{300};
};

class Application
{
private:
    Window m_window;
    Renderer m_renderer;
    Scene m_scene;
    BenchmarkOptions m_benchmark;

    void updateScene(float deltaTime);
    int runBenchmark();

public:
    explicit Application(BenchmarkOptions benchmark = {});
    int run();
};
