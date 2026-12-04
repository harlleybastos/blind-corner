#include "platform.hpp"
#include "room_draw.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include "camera.hpp"

int main() try {
    const Sdl sdl;

    const auto window = makeWindow();

    const auto context = makeContext(window.get());

    const Gl gl;

    const RoomDraw room(gl);

    SDL_Log("OpenGL %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)));

    const bool vsync = SDL_GL_SetSwapInterval(1);

    bool flashlight = true;

    Camera camera;

    require(SDL_SetWindowRelativeMouseMode(window.get(), true));

    auto last = SDL_GetTicksNS();

    while (true) {

        SDL_Event event{};

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return 0;
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) return 0;

            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && event.key.scancode == SDL_SCANCODE_F) flashlight = !flashlight;

            if (event.type == SDL_EVENT_MOUSE_MOTION) camera.look(event.motion.xrel, event.motion.yrel);
        }

        int width{}, height{};

        require(SDL_GetWindowSizeInPixels(window.get(), &width, &height));

        if (width <= 0 || height <= 0) {
            SDL_Delay(16);

            continue;
        }

        const auto projection = glm::perspective(glm::radians(65.0f), static_cast<float>(width) / height, 0.05f, 30.0f);

        const auto now = SDL_GetTicksNS();

        const float seconds = std::min(static_cast<float>(now - last) * 1e-9f, 0.05f);

        last = now;

        const bool* held = SDL_GetKeyboardState(nullptr);

        const float ahead = static_cast<float>(held[SDL_SCANCODE_W] - held[SDL_SCANCODE_S]);

        const float sideways = static_cast<float>(held[SDL_SCANCODE_D] - held[SDL_SCANCODE_A]);

        camera.walk(ahead, sideways, seconds);

        const auto aim = camera.forward();

        const auto view = glm::lookAt(camera.eye, camera.eye + aim, glm::vec3(0, 1, 0));

        room.frame(projection * view, width, height, camera.eye, aim, flashlight);

        require(SDL_GL_SwapWindow(window.get()));

        if (!vsync) SDL_Delay(16);
    }
} catch (const std::exception& error) {
    SDL_Log("%s", error.what());

    return 1;
}