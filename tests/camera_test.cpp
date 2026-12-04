#include "../src/camera.hpp"
#include <cstdlib>

int main() {
    Camera direct, diagonal;

    const auto origin = direct.eye;

    direct.walk(1, 0, 0.25f);

    diagonal.walk(1, 1, 0.25f);

    if (std::abs(direct.eye.z - origin.z + 0.55f) > 0.0001f) return EXIT_FAILURE;

    if (std::abs(glm::length(diagonal.eye - origin) - 0.55f) > 0.0001f) return EXIT_FAILURE;

    diagonal.look(0, -10000);

    if (diagonal.pitch < 1.34f || diagonal.pitch > 1.36f) return EXIT_FAILURE;

    diagonal.walk(0, -1, 10.0f);

    if (diagonal.eye.x < -1.19f || diagonal.eye.x > -1.17f) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}