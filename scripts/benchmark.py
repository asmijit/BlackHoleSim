#!/usr/bin/env python3
"""Reproducible static workload benchmark for BlackHoleSimulator.

This script audits the checked-in renderer configuration.  It reports
deterministic upper bounds for the default scene; it does not report FPS or
claim hardware performance measurements.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def read(relative_path: str) -> str:
    return (ROOT / relative_path).read_text(encoding="utf-8")


def match_int(source: str, pattern: str, description: str) -> int:
    found = re.search(pattern, source)
    if not found:
        raise ValueError(f"Could not find {description}.")
    return int(found.group(1))


def function_body(source: str, signature: str) -> str:
    start = source.find(signature)
    if start == -1:
        raise ValueError(f"Could not find {signature}.")
    body_start = source.find("{", start)
    depth = 0
    for index in range(body_start, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[body_start : index + 1]
    raise ValueError(f"Could not parse {signature}.")


def benchmark() -> dict[str, int | str]:
    window = read("include/Window.hpp")
    settings = read("include/SimulationSettings.hpp")
    mesh = read("src/Mesh.cpp")
    renderer = read("src/Renderer.cpp")
    fragment_shader = read("shaders/triangle.frag")

    width = match_int(window, r"m_width\{(\d+)\}", "default window width")
    height = match_int(window, r"m_height\{(\d+)\}", "default window height")
    max_steps = match_int(settings, r"maxSteps\{(\d+)\}", "maximum step count")

    required_shader_tokens = (
        "#version 460 core",
        "RayState traceRay",
        "for (int i = 0; i < uMaxSteps; ++i)",
        "intersectAccretionDisk",
    )
    missing = [token for token in required_shader_tokens if token not in fragment_shader]
    if missing:
        raise ValueError("Shader validation failed: " + ", ".join(missing))

    acceleration_calls_per_step = len(
        re.findall(r"computeAcceleration\(", fragment_shader)
    ) - 1  # Exclude the function definition.
    if acceleration_calls_per_step != 2:
        raise ValueError(
            "Expected exactly two acceleration evaluations per RK2 step; "
            f"found {acceleration_calls_per_step}."
        )

    vertex_array = re.search(
        r"constexpr\s+float\s+vertices\[\]\s*=\s*\{(.*?)\};",
        mesh,
        re.DOTALL,
    )
    if not vertex_array or "m_vertexCount = sizeof(vertices)" not in mesh:
        raise ValueError("Could not validate the full-screen vertex buffer.")
    components_per_vertex = 3
    bytes_per_float = 4
    component_count = len(
        re.findall(r"[-+]?\d+(?:\.\d*)?f", vertex_array.group(1))
    )
    if component_count % components_per_vertex:
        raise ValueError("Vertex buffer component count is not divisible by three.")
    vertex_count = component_count // components_per_vertex
    uniform_updates = sum(
        len(re.findall(r"m_shader\.set(?:Vec2|Vec3|Float|Int)\(", body))
        for body in (
            function_body(renderer, "void Renderer::uploadCamera"),
            function_body(renderer, "void Renderer::uploadSimulation"),
            function_body(renderer, "void Renderer::uploadBlackHole"),
        )
    )

    pixels = width * height
    max_integration_steps = pixels * max_steps
    return {
        "benchmark_type": "static workload upper bound",
        "resolution": f"{width}x{height}",
        "pixels_per_frame": pixels,
        "primary_rays_per_frame": pixels,
        "integration_method": "midpoint (RK2)",
        "max_steps_per_ray": max_steps,
        "max_integration_steps_per_frame": max_integration_steps,
        "acceleration_evaluations_per_step": acceleration_calls_per_step,
        "max_acceleration_evaluations_per_frame": (
            max_integration_steps * acceleration_calls_per_step
        ),
        "max_disk_intersection_tests_per_frame": max_integration_steps,
        "draw_calls_per_frame": 1,
        "triangles_per_frame": 2,
        "static_vertex_buffer_bytes": vertex_count * components_per_vertex * bytes_per_float,
        "uniform_updates_per_frame": uniform_updates,
        "shader_glsl_version": "4.60 core",
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--json", action="store_true", help="emit JSON")
    args = parser.parse_args()

    try:
        results = benchmark()
    except (OSError, ValueError) as error:
        print(f"Benchmark validation failed: {error}", file=sys.stderr)
        return 1

    if args.json:
        print(json.dumps(results, indent=2))
        return 0

    print("BlackHoleSimulator static workload benchmark")
    print("Scope: source-validated upper bounds; not an FPS measurement.")
    for key, value in results.items():
        if key != "benchmark_type":
            print(f"{key.replace('_', ' ')}: {value}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
