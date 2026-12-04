#include "../src/mesh.hpp"
#include <glm/geometric.hpp>
#include <cstdlib>

int main() {
    const auto vertices = makeRoom();

    if (vertices.size() != 54) return EXIT_FAILURE;

    for (std::size_t i = 0; i < vertices.size(); i += 3) {
        const auto a = vertices[i + 1] - vertices[i];

        const auto b = vertices[i + 2] - vertices[i];

        if (glm::dot(glm::cross(a,b), glm::cross(a,b)) < 0.0001f) return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}