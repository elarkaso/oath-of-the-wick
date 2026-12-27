cmake_minimum_required(VERSION 3.24)
project(OathOfTheWick LANGUAGES C)

include(FetchContent)

# CMake uses the same raylib release on Linux and Windows.
set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples")
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
    URL_HASH SHA256=2b3ee1e2120c7a0796b33062c7e9a694dd8a8caa56a96319ac8c8ecf54a90d0b
)
FetchContent_MakeAvailable(raylib)

add_executable(oath_of_the_wick main.c)
set_target_properties(oath_of_the_wick PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
target_link_libraries(oath_of_the_wick PRIVATE raylib)
