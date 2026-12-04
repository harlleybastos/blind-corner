#pragma once

#include "program.hpp"
#include "vertex.hpp"
#include "fragment.hpp"
#include "mesh.hpp"
#include <glm/gtc/type_ptr.hpp>

struct RoomDraw {
    const Gl& gl;

    const GLuint program;

    const GLint matrix;

    const GLint eyeUniform;

    const GLint aimUniform;

    const GLint lightUniform;

    GLuint vao{};

    GLuint vbo{};

    GLsizei count{};

    explicit RoomDraw(const Gl& api) : gl(api), program(link(api, vertexSource, fragmentSource)), matrix(gl.glGetUniformLocation(program, "viewProjection")),

        eyeUniform(gl.glGetUniformLocation(program, "eye")),
        aimUniform(gl.glGetUniformLocation(program, "aim")),
        lightUniform(gl.glGetUniformLocation(program, "flashlight")) {
        const auto positions = makeRoom();

        count = static_cast<GLsizei>(positions.size());

        gl.glGenVertexArrays(1, &vao);

        gl.glBindVertexArray(vao);

        gl.glGenBuffers(1, &vbo);

        gl.glBindBuffer(GL_ARRAY_BUFFER, vbo);

        gl.glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(positions.size() * sizeof(glm::vec3)), positions.data(), GL_STATIC_DRAW);

        gl.glEnableVertexAttribArray(0);

        gl.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);

        glEnable(GL_DEPTH_TEST);

        gl.glUseProgram(program);
    }

    RoomDraw(const RoomDraw&) = delete;

    RoomDraw& operator=(const RoomDraw&) = delete;


    ~RoomDraw() {
        gl.glUseProgram(0);

        gl.glDeleteVertexArrays(1, &vao);

        gl.glDeleteBuffers(1, &vbo);

        gl.glDeleteProgram(program);
    }


    void frame(const glm::mat4& viewProjection, int width, int height, const glm::vec3& eye, const glm::vec3& aim, bool light) const {
        glViewport(0, 0, width, height);

        glClearColor(0.03f, 0.025f, 0.03f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        gl.glUniformMatrix4fv(matrix, 1, GL_FALSE, glm::value_ptr(viewProjection));

        gl.glUniform3fv(eyeUniform, 1, glm::value_ptr(eye));

        gl.glUniform3fv(aimUniform, 1, glm::value_ptr(aim));

        gl.glUniform1i(lightUniform, light);

        glDrawArrays(GL_TRIANGLES, 0, count);
    }
};