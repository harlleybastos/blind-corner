# Blind Corner

I built this first-person horror room in C++20 for a video on my YouTube channel, Harlley Bastos. Walk past the pillar and sweep the flashlight across the far wall. The geometry, surface patterns and light are generated in code using SDL3, OpenGL 3.3 Core and GLM.

## Build and run

From the project directory in an MSYS2 **UCRT64** shell:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,sdl3,glm}
cmake -S . -B build -G Ninja
cmake --build build
./build/first_room.exe
```

**Controls** · WASD to walk, mouse to look, F to toggle the flashlight, Esc to quit.

To run the geometry and camera tests:

```sh
ctest --test-dir build --output-on-failure
```
