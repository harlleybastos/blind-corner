#pragma once

inline constexpr const char* fragmentSource = R"GLSL(#version 330 core
in vec3 world;
out vec4 color;

uniform vec3 eye;
uniform vec3 aim;
uniform bool flashlight;
void main() {
    bool floorSurface = world.y < 0.015;
    vec3 surface = floorSurface ? vec3(0.37, 0.39, 0.42) : vec3(0.52, 0.51, 0.48);
    vec2 tile = abs(fract(world.xz) - 0.5);
    float pattern = floorSurface ? (max(tile.x, tile.y) > 0.46 ? 0.55 : 1.0) : mix(0.75, 1.0, smoothstep(1.0, 1.4, world.y));
    bool marker = world.z < -7.99 && abs(world.x) < 0.2 && abs(world.y - 1.8) < 0.07;

    float grout = smoothstep(0.446, 0.480, max(tile.x, tile.y));
    float seamAxis = abs(dFdx(world.x)) + abs(dFdy(world.x)) < 0.0001 ? world.z : world.x;
    float rib = smoothstep(0.44, 0.49, abs(fract(seamAxis * 2.0) - 0.5));
    vec3 panel = mix(vec3(0.24, 0.29, 0.30), vec3(0.45, 0.42, 0.36), step(1.17, world.y));
    surface = floorSurface ? surface * mix(1.0, 0.36, grout) : panel * mix(1.0, 0.68, rib);

    vec3 offset = world - eye;
    float distanceToLight = length(offset);

    float alignment = dot(offset / max(distanceToLight, 0.001), aim);

    float cone = smoothstep(0.82, 0.96, alignment);
    float beam = flashlight ? 2.7 * cone / (1.0 + 0.075 * distanceToLight * distanceToLight) : 0.0;
    color = vec4(marker ? vec3(0.70, 0.08, 0.035) : surface * pattern * (0.20 + beam), 1.0);
}
)GLSL";