#pragma once

inline constexpr const char* fragmentSource = R"GLSL(#version 330 core
in vec3 world;
out vec4 color;

void main() {
    bool floorSurface = world.y < 0.015;
    vec3 surface = floorSurface ? vec3(0.37, 0.39, 0.42) : vec3(0.52, 0.51, 0.48);
    vec2 tile = abs(fract(world.xz) - 0.5);
    float pattern = floorSurface ? (max(tile.x, tile.y) > 0.46 ? 0.55 : 1.0) : mix(0.75, 1.0, smoothstep(1.0, 1.4, world.y));
    bool marker = world.z < -7.99 && abs(world.x) < 0.2 && abs(world.y - 1.8) < 0.07;

    color = vec4(marker ? vec3(0.82, 0.13, 0.06) : surface * pattern, 1.0);
}
)GLSL";
