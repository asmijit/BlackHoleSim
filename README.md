# Black Hole Simulator

A compact real-time black-hole visualizer written in C++20, GLFW, GLM, and OpenGL. A fragment shader traces each camera ray through a normalized, Newtonian-inspired gravity field using midpoint (RK2) integration.

It renders:

- event-horizon capture;
- deflected stars and a faint celestial grid, making lensing visible;
- an equatorial accretion disk;
- an orbit camera controlled at runtime.

> This is an educational visual simulation, not a numerically accurate general-relativistic Schwarzschild solver.

## Inspiration

This project is inspired by Kavan's [black_hole simulator](https://github.com/kavan010/black_hole), particularly its exploration of ray tracing, accretion disks, and black-hole visualization. This repository is an independent implementation built around its own CMake/GLAD engine architecture.

## Requirements

- CMake 3.20 or newer
- A C++20 compiler
- GLFW development package
- GLM development package
- An OpenGL 4.6-capable graphics driver

For Debian/Ubuntu-based systems:

```bash
sudo apt install cmake g++ libglfw3-dev libglm-dev
```

## Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build/bin
./BlackHoleSimulator
```

Run the executable from `build/bin`: the build copies `shaders/triangle.vert` and `shaders/triangle.frag` into that directory automatically.

## Controls

| Key | Action |
| --- | --- |
| Arrow keys | Orbit around the black hole |
| Q / E | Zoom in / out |
| R | Reset the camera |
| Escape | Quit |

## Project layout

| Path | Purpose |
| --- | --- |
| `include/` | Small engine and scene interfaces |
| `src/` | Application loop, camera, window, shader, mesh, and renderer implementations |
| `shaders/triangle.vert` | Full-screen quad vertex shader |
| `shaders/triangle.frag` | Ray generation, midpoint integration, sky, and disk rendering |
| `third_party/glad/` | Vendored OpenGL loader |

## Rendering pipeline

1. `Application` updates the orbit camera and passes the `Scene` to `Renderer`.
2. `Renderer` uploads camera, black-hole, and integration values as shader uniforms.
3. The fragment shader generates a ray for each pixel.
4. The ray is integrated until it reaches the event horizon, intersects the disk, escapes, or uses its step budget.
5. The shader renders black, disk emission, or the lensed star environment accordingly.

## Tuning the simulation

Defaults are deliberately kept in ordinary scene structs:

- `include/BlackHole.hpp`: mass, horizon radius, influence radius, and disk dimensions.
- `include/SimulationSettings.hpp`: gravity scale, integration step size, and maximum steps.

Higher step counts improve the ray path at a GPU cost. Keep `stepSize` small enough that rays do not jump across the event horizon or accretion disk.

## Reproducible workload benchmark

The project includes a source-audited benchmark script that validates the default renderer configuration and reports deterministic **upper-bound workload metrics**. It is deliberately not an FPS benchmark: frame rate depends on the GPU, graphics driver, display configuration, and vsync.

```bash
python3 scripts/benchmark.py
python3 scripts/benchmark.py --json
```

For the default 800x600 configuration, the benchmark verifies:

| Metric | Value |
| --- | ---: |
| Primary rays per frame | 480,000 |
| Integration method | Midpoint (RK2) |
| Maximum integration steps per ray | 600 |
| Maximum integration steps per frame | 288,000,000 |
| Maximum gravity evaluations per frame | 576,000,000 |
| Maximum accretion-disk intersection tests per frame | 288,000,000 |
| Rendering commands | One draw call for a two-triangle full-screen quad |
| Application-managed geometry | 72-byte static vertex buffer |
| Renderer state updates | 17 uniform updates per frame |

Rays frequently exit, hit the event horizon, or intersect the disk before reaching the 600-step cap, so these are conservative upper bounds rather than average per-frame counts. For an FPS claim, record average FPS, 1% low FPS, and median frame time on the target machine and always include the GPU model, driver, resolution, and vsync state.
