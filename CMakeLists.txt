cmake_minimum_required(VERSION 3.16)

project(Breakout LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 448c1fd20556dab41dd9f27252d56763065a6f27
)

FetchContent_MakeAvailable(raylib)

add_executable(Breakout src/main.cpp)

target_link_libraries(Breakout PRIVATE raylib)

set_target_properties(Breakout PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
