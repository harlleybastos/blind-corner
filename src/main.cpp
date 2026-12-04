#include "platform.hpp"
#include "room_draw.hpp"
#include <glm/gtc/matrix_transform.hpp>
int main() try {
    const Sdl sdl;

    const auto window = makeWindow();

    const auto context = makeContext(window.get());

    const Gl gl;

    const RoomDraw room(gl);

    SDL_Log("OpenGL %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)));

    const bool vsync = SDL_GL_SetSwapInterval(1);

    while (true) {

        SDL_Event event{};

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return 0;
        }

        int width{}, height{};

        require(SDL_GetWindowSizeInPixels(window.get(), &width, &height));

        if (width <= 0 || height <= 0) {
            SDL_Delay(16);

            continue;
        }

        const auto projection = glm::perspective(glm::radians(65.0f), static_cast<float>(width) / height, 0.05f, 30.0f);

        const auto view = glm::lookAt(glm::vec3(0, 1.55f, 0.35f), glm::vec3(0, 1.55f, -1), glm::vec3(0, 1, 0));
        room.frame(projection * view, width, height);
        require(SDL_GL_SwapWindow(window.get()));

        if (!vsync) SDL_Delay(16);
    }
} catch (const std::exception& error) {
    SDL_Log("%s", error.what());

    return 1;
}
