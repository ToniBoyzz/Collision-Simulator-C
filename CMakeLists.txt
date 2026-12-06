cmake_minimum_required(VERSION 3.20)
project(SimuladorDeColisoes C)

set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(SimuladorDeColisoes main.c)
target_link_libraries(SimuladorDeColisoes raylib)