#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

inline void require(bool ok) {
    if (!ok) throw std::runtime_error(SDL_GetError());
}

struct Sdl {
    Sdl() { require(SDL_Init(SDL_INIT_VIDEO)); }

    ~Sdl() { SDL_Quit(); }

    Sdl(const Sdl&) = delete;

    Sdl& operator=(const Sdl&) = delete;
};

inline auto makeWindow() {

    for (const auto& [attribute, value] : {
        std::pair{SDL_GL_CONTEXT_MAJOR_VERSION, 3},
        std::pair{SDL_GL_CONTEXT_MINOR_VERSION, 3},
        std::pair{SDL_GL_CONTEXT_PROFILE_MASK, static_cast<int>(SDL_GL_CONTEXT_PROFILE_CORE)},
        std::pair{SDL_GL_DEPTH_SIZE, 24},
        std::pair{SDL_GL_DOUBLEBUFFER, 1}}) {
        require(SDL_GL_SetAttribute(attribute, value));
    }

    auto* window = SDL_CreateWindow("The First Room", 960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    require(window != nullptr);

    return std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>(window, SDL_DestroyWindow);
}

inline auto makeContext(SDL_Window* window) {
    auto context = SDL_GL_CreateContext(window);

    require(context != nullptr);

    return std::unique_ptr<std::remove_pointer_t<SDL_GLContext>, decltype(&SDL_GL_DestroyContext)>(context, SDL_GL_DestroyContext);
}