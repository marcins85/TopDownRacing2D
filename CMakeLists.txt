cmake_minimum_required(VERSION 3.20)

project(TopDownRacing2D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

add_executable(TopDownRacing2D
    src/main.cpp
)

target_include_directories(TopDownRacing2D PRIVATE include)

target_link_libraries(TopDownRacing2D PRIVATE raylib)