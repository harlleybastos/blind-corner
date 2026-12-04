cmake_minimum_required(VERSION 3.24)
project(the_first_room LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package(SDL3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(first_room src/main.cpp)

target_link_libraries(first_room PRIVATE SDL3::SDL3 OpenGL::GL glm::glm)

enable_testing()

add_executable(room_test tests/room_test.cpp)

target_link_libraries(room_test PRIVATE glm::glm)

add_test(NAME room_geometry COMMAND room_test)

add_executable(camera_test tests/camera_test.cpp)

target_link_libraries(camera_test PRIVATE glm::glm)

add_test(NAME camera_motion COMMAND camera_test)
