#pragma once

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <algorithm>
#include <cmath>

struct Camera {
    glm::vec3 eye{0, 1.55f, 0.35f};

    float yaw{};

    float pitch{};

    glm::vec3 forward() const {

        return {std::sin(yaw) * std::cos(pitch), std::sin(pitch), -std::cos(yaw) * std::cos(pitch)};
    }

    void look(float dx, float dy) {
        yaw = std::remainder(yaw + dx * 0.0025f, 6.2831853f);

        pitch = std::clamp(pitch - dy * 0.0025f, -1.35f, 1.35f);
    }

    void walk(float ahead, float sideways, float seconds) {
        const glm::vec3 flat{std::sin(yaw), 0, -std::cos(yaw)};

        const glm::vec3 right{-flat.z, 0, flat.x};

        const auto movement = ahead * flat + sideways * right;

        const auto length = glm::length(movement);

        if (length > 0) eye += movement / length * (2.2f * seconds);

        eye.x = std::clamp(eye.x, -1.18f, 1.8f);

        eye.z = std::clamp(eye.z, -7.8f, 1.8f);
    }
};