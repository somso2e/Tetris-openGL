cmake_minimum_required(VERSION 3.16)
project(tetris VERSION 0.1.0 LANGUAGES C CXX)

option(TETRIS_BUILD_PYTHON "Build the tetris Python module" OFF)

# Everything lands next to each other in the build folder: the executable,
# libengine, the Python modules and res/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_subdirectory(engine)

file(GLOB_RECURSE TETRIS_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
    ${CMAKE_SOURCE_DIR}/src/*.hpp)
list(FILTER TETRIS_SOURCES EXCLUDE REGEX ".*/src/Main\\.cpp$")
list(FILTER TETRIS_SOURCES EXCLUDE REGEX ".*/pytetris\\.cpp$")

# The game without main(), shared by the executable and the Python module
add_library(tetris_game STATIC ${TETRIS_SOURCES})
set_target_properties(tetris_game PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(tetris_game PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tetris_game PUBLIC engine)
target_compile_features(tetris_game PUBLIC cxx_std_23)

add_executable(tetris ${CMAKE_SOURCE_DIR}/src/Main.cpp)
target_link_libraries(tetris PRIVATE tetris_game)

add_custom_target(tetris_resources
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/res/ ${CMAKE_BINARY_DIR}/res/)
add_dependencies(tetris tetris_resources)

if(TETRIS_BUILD_PYTHON)
    find_package(Python COMPONENTS Interpreter Development REQUIRED)
    find_package(pybind11 CONFIG REQUIRED)

    pybind11_add_module(tetris_python ${CMAKE_SOURCE_DIR}/src/game/pytetris.cpp)
    set_target_properties(tetris_python PROPERTIES OUTPUT_NAME tetris)
    target_link_libraries(tetris_python PRIVATE tetris_game)
    # Defined in engine/CMakeLists.txt
    engine_add_python_stubs(tetris_python tetris)
    add_dependencies(tetris_python tetris_resources)
endif()
