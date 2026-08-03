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

## Benchmarking

The project includes two complementary benchmarks: a source-audited workload report for deterministic limits, and an opt-in runtime GPU benchmark for hardware-specific results. The runtime benchmark measures GPU render work only: it disables vsync and excludes buffer swaps, so it should not be described as display FPS or end-to-end frame time.

### Reference result

This result was captured with the checked-in default scene and a 600-step maximum:

| Metric | Result |
| --- | ---: |
| Actual framebuffer resolution | 2400 × 1350 |
| Warm-up frames | 120 |
| Timed frames | 300 |
| Mean GPU render time | 157.332 ms |
| Median GPU render time | 158.609 ms |
| P95 GPU render time | 159.075 ms |
| Average executed RK2 steps per ray | 296.280 |
| GPU / driver | AMD Radeon Graphics; Mesa 26.1.0-arch2.1 |
| OpenGL context | 4.6 Compatibility Profile |

The command requested a 1920 × 1080 window, but desktop scaling produced a 2400 × 1350 framebuffer. The framebuffer resolution printed by the program is the authoritative benchmark resolution.

### Run the GPU benchmark on your device

Build in Release mode, then run from `build/bin` so the shader assets are found:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build/bin
./BlackHoleSimulator --benchmark --width 1920 --height 1080 --warmup 120 --frames 300
```

The benchmark starts with a reset, stationary camera; warms up the GPU; collects one `GL_TIME_ELAPSED` sample per timed frame; and closes automatically when complete. It prints the actual framebuffer resolution, GPU renderer and OpenGL driver version, mean/median/P95 GPU render time, and average executed RK2 steps per ray. Step statistics are collected in a separate, untimed instrumentation pass.

For comparable runs, close GPU-heavy applications and retain the same Release build, resolution, step cap, warm-up count, and sample count. Desktop scaling can make the actual framebuffer differ from the requested `--width` and `--height`; always report the resolution printed by the program. On the reference display's 125% scaling, requesting `--width 1536 --height 864` yields a 1920 × 1080 framebuffer.

Other benchmark options are `--width N`, `--height N`, `--warmup N`, and `--frames N`. Run `./BlackHoleSimulator --help` for the command synopsis.

### Static workload report

The source-audited script validates the default renderer configuration and reports deterministic upper bounds; it does not measure hardware performance.

```bash
python3 scripts/benchmark.py
python3 scripts/benchmark.py --json
```

For the default 800 × 600 interactive configuration, it verifies:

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

Rays often escape, hit the event horizon, or intersect the disk before reaching the 600-step cap, so these workload figures are conservative upper bounds rather than average per-frame counts.
