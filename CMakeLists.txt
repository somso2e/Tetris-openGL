cmake_minimum_required(VERSION 3.16)
project(tetris VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Options to control build
option(BUILD_EXECUTABLE "Build the tetris executable" ON)
option(BUILD_PYTHON_MODULE "Build the Python module using pybind11" ON)

find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)
find_package(Freetype REQUIRED)
find_package(ZLIB REQUIRED)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

include_directories(
    ${OPENGL_INCLUDE_DIRS}
    ${FREETYPE_INCLUDE_DIR_ft2build}
    ${ZLIB_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/dependencies
    ${CMAKE_SOURCE_DIR}/dependencies/glad/include
    ${CMAKE_SOURCE_DIR}/src)

# FetchContent for nlohmann_json
include(FetchContent)
FetchContent_Declare(nlohmann_json URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz)
FetchContent_MakeAvailable(nlohmann_json)

# Core library (Logic only, headless)
set(CORE_SOURCES src/core/TetrisLogic.cpp src/core/TetrisLogic.hpp src/core/Tetromino.hpp)

add_library(tetris_core STATIC ${CORE_SOURCES})
target_include_directories(tetris_core PUBLIC src/)

# Graphics library (depends on core)
set(GRAPHICS_SOURCES
    dependencies/glad/src/glad.c
    src/engine/error.cpp
    src/engine/error.hpp
    src/engine/renderer.cpp
    src/engine/renderer.hpp
    src/engine/shader.cpp
    src/engine/shader.hpp
    src/engine/stb.cpp
    src/graphics/TetrisRenderer.cpp
    src/graphics/TetrisRenderer.hpp
    src/graphics/Application.cpp
    src/graphics/Application.hpp
    src/graphics/Settings.cpp
    src/graphics/GameUI.cpp
    src/graphics/GameUI.hpp)

add_library(tetris_graphics STATIC ${GRAPHICS_SOURCES})
target_link_libraries(
    tetris_graphics
    PUBLIC tetris_core
           glfw
           OpenGL::GL
           ${FREETYPE_LIBRARY}
           ${ZLIB_LIBRARIES})

# Graphical Executable
if(BUILD_EXECUTABLE)
    add_executable(tetris_app src/main.cpp)
    target_link_libraries(tetris_app tetris_graphics)
    add_custom_command(
        TARGET tetris_app
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/res/ $<TARGET_FILE_DIR:tetris_app>/res/)
endif()

# Python module
if(BUILD_PYTHON_MODULE)
    find_package(Python COMPONENTS Interpreter Development)
    find_package(pybind11 CONFIG REQUIRED)

    pybind11_add_module(Tetris src/pyAPI.cpp)
    target_link_libraries(Tetris PRIVATE tetris_core tetris_graphics nlohmann_json::nlohmann_json)
    target_include_directories(Tetris PRIVATE src/)
endif()

# Tests
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip)
    set(gtest_force_shared_crt
        ON
        CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(
        tetris_tests
        tests/test_graphics.cpp
        tests/test_logic.cpp
        tests/test_settings.cpp
        tests/test_tetromino.cpp)
    target_link_libraries(
        tetris_tests
        PRIVATE tetris_core
                tetris_graphics
                nlohmann_json::nlohmann_json
                gtest_main)
    target_include_directories(tetris_tests PRIVATE src/)
    include(GoogleTest)
    gtest_discover_tests(tetris_tests)
    add_custom_command(
        TARGET tetris_tests
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/res/ $<TARGET_FILE_DIR:tetris_tests>/res/)
endif()
