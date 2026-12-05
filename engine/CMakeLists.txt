# The engine is its own project: add it to another one with
#   add_subdirectory(path/to/engine)
#   target_link_libraries(<target> PRIVATE engine)
cmake_minimum_required(VERSION 3.16)
project(engine VERSION 0.1.0 LANGUAGES C CXX)

option(ENGINE_BUILD_PYTHON "Build the engine Python module" OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(Freetype REQUIRED)
find_package(ZLIB REQUIRED)

set(ENGINE_DEPENDENCIES ${CMAKE_CURRENT_SOURCE_DIR}/dependencies)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.hpp)
# The Python bindings are their own module, not part of the library
list(FILTER ENGINE_SOURCES EXCLUDE REGEX ".*/pyengine\\.cpp$")

# Shared, so the game and both Python modules use one copy of the engine
# (and of the OpenGL function pointers glad loads)
add_library(engine SHARED
    ${ENGINE_SOURCES}
    ${ENGINE_DEPENDENCIES}/glad/src/glad.c)

target_compile_features(engine PUBLIC cxx_std_20)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${ENGINE_DEPENDENCIES}
    ${ENGINE_DEPENDENCIES}/glad/include)

target_link_libraries(engine PUBLIC
    OpenGL::GL
    glfw
    glm::glm
    Freetype::Freetype
    ZLIB::ZLIB
    ${CMAKE_DL_LIBS})

# The engine's own resources (shaders) go next to the library file, where
# the Renderer looks for them. The parent project may choose the folder.
if(CMAKE_LIBRARY_OUTPUT_DIRECTORY)
    set(ENGINE_OUTPUT_DIR ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
else()
    set(ENGINE_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR})
endif()
set_target_properties(engine PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${ENGINE_OUTPUT_DIR})

add_custom_target(engine_resources
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/res/ ${ENGINE_OUTPUT_DIR}/res/)
add_dependencies(engine engine_resources)

# Writes <module>.pyi next to a Python module after each build, so language
# servers get autocomplete. Uses pybind11-stubgen from the Python CMake found
# (pick another one with -DPython_EXECUTABLE=...). Skipped with a warning if
# it isn't installed.
function(engine_add_python_stubs target module)
    if(NOT DEFINED ENGINE_HAS_STUBGEN)
        execute_process(
            COMMAND ${Python_EXECUTABLE} -c "import pybind11_stubgen"
            RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
        if(result EQUAL 0)
            set(ENGINE_HAS_STUBGEN ON CACHE INTERNAL "")
        else()
            set(ENGINE_HAS_STUBGEN OFF CACHE INTERNAL "")
        endif()
    endif()
    if(NOT ENGINE_HAS_STUBGEN)
        message(WARNING "pybind11-stubgen not found for ${Python_EXECUTABLE}, "
                        "no ${module}.pyi will be generated "
                        "(pip install pybind11-stubgen, then reconfigure)")
        return()
    endif()

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E env PYTHONPATH=$<TARGET_FILE_DIR:${target}>
            ${Python_EXECUTABLE} -m pybind11_stubgen ${module}
            --output-dir $<TARGET_FILE_DIR:${target}>
        COMMENT "Generating ${module}.pyi"
        VERBATIM)
endfunction()

if(ENGINE_BUILD_PYTHON)
    find_package(Python COMPONENTS Interpreter Development REQUIRED)
    find_package(pybind11 CONFIG REQUIRED)

    pybind11_add_module(engine_python ${CMAKE_CURRENT_SOURCE_DIR}/src/engine/pyengine.cpp)
    set_target_properties(engine_python PROPERTIES OUTPUT_NAME engine)
    target_link_libraries(engine_python PRIVATE engine)
    engine_add_python_stubs(engine_python engine)
endif()
