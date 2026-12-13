cmake_minimum_required(VERSION 3.20)

project(TopDownRacing2D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

set(FETCHCONTENT_QUIET OFF)
set(CMAKE_MESSAGE_LOG_LEVEL VERBOSE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

message(STATUS "Downloading and configuring raylib...")

FetchContent_MakeAvailable(raylib)

message(STATUS "Raylib configured successfully.")

add_executable(TopDownRacing2D
    src/main.cpp
    src/Game.cpp
    src/Car.cpp
)

target_include_directories(TopDownRacing2D PRIVATE include)

target_link_libraries(TopDownRacing2D PRIVATE raylib)
