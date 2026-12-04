#pragma once

#include "gl.hpp"
#include <string>

inline GLuint compile(const Gl& gl, GLenum stage, const char* source) {
    const GLuint shader = gl.glCreateShader(stage);

    if (!shader) throw std::runtime_error("Cannot allocate shader");

    gl.glShaderSource(shader, 1, &source, nullptr);

    gl.glCompileShader(shader);

    GLint status{};

    gl.glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (status == GL_TRUE) return shader;

    char log[2048]{};

    gl.glGetShaderInfoLog(shader, sizeof(log), nullptr, log);

    throw std::runtime_error(std::string(stage == GL_VERTEX_SHADER ? "Vertex shader: " : "Fragment shader: ") + log);
}


inline GLuint link(const Gl& gl, const char* vertex, const char* fragment) {
    const auto vs = compile(gl, GL_VERTEX_SHADER, vertex);

    const auto fs = compile(gl, GL_FRAGMENT_SHADER, fragment);

    const auto program = gl.glCreateProgram();

    if (!program) throw std::runtime_error("Cannot allocate program");

    gl.glAttachShader(program, vs);

    gl.glAttachShader(program, fs);

    gl.glLinkProgram(program);

    GLint status{};

    gl.glGetProgramiv(program, GL_LINK_STATUS, &status);

    if (status != GL_TRUE) {
        char log[2048]{};

        gl.glGetProgramInfoLog(program, sizeof(log), nullptr, log);

        throw std::runtime_error(std::string("Program link: ") + log);
    }

    gl.glDetachShader(program, vs);

    gl.glDetachShader(program, fs);

    gl.glDeleteShader(vs);

    gl.glDeleteShader(fs);

    return program;
}