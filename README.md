# Black Hole Simulator

A real-time, GPU fragment-shader black-hole visualizer. It uses a normalized, Newtonian-inspired gravitational field with midpoint (RK2) ray integration; it is a visual simulation, not a full general-relativistic Schwarzschild solver.

The renderer includes:

- event-horizon capture;
- gravitational deflection of background stars and a reference grid;
- an equatorial accretion disk;
- scene-driven black-hole and integration parameters.

## Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
cd build/bin
./BlackHoleSimulator
```

The project needs development packages for GLFW and GLM. The build output includes the required shader files in `build/bin/shaders`.

## Controls

- Arrow keys: orbit around the black hole
- Q / E: zoom in / out
- R: reset the camera
- Escape: quit

Simulation defaults are in `include/BlackHole.hpp` and `include/SimulationSettings.hpp`.
