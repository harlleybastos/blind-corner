#pragma once

#include <glm/vec3.hpp>
#include <vector>

inline auto makeRoom() {
    std::vector<glm::vec3> vertices;
    vertices.reserve(54);

    const auto quad = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {

        vertices.insert(vertices.end(), {a, b, c, a, c, d});
    };

    quad({-2,0,2}, {2,0,2}, {2,0,-8}, {-2,0,-8});

    quad({-2,2.7f,-8}, {2,2.7f,-8}, {2,2.7f,2}, {-2,2.7f,2});

    quad({-2,0,-8}, {2,0,-8}, {2,2.7f,-8}, {-2,2.7f,-8});

    quad({2,0,2}, {-2,0,2}, {-2,2.7f,2}, {2,2.7f,2});

    quad({-2,0,2}, {-2,0,-8}, {-2,2.7f,-8}, {-2,2.7f,2});

    quad({2,0,-8}, {2,0,2}, {2,2.7f,2}, {2,2.7f,-8});

    quad({-2,0,-2.2f}, {-1.28f,0,-2.2f}, {-1.28f,2.7f,-2.2f}, {-2,2.7f,-2.2f});

    quad({-1.28f,0,-2.2f}, {-1.28f,0,-2.8f}, {-1.28f,2.7f,-2.8f}, {-1.28f,2.7f,-2.2f});

    quad({-1.28f,0,-2.8f}, {-2,0,-2.8f}, {-2,2.7f,-2.8f}, {-1.28f,2.7f,-2.8f});

    return vertices;
}