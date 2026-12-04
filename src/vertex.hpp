#pragma once

inline constexpr const char* vertexSource = R"GLSL(#version 330 core
layout(location = 0) in vec3 position;
uniform mat4 viewProjection;
out vec3 world;
void main() {
    world = position;

    gl_Position = viewProjection * vec4(position, 1.0);
}
)GLSL";