cmake_minimum_required(VERSION 3.19)

# Project version
set(VERSION_SOURCE_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/version.json"
)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${VERSION_SOURCE_FILE}"
)

file(READ "${VERSION_SOURCE_FILE}" VERSION_JSON)

string(JSON VERSION_MAJOR GET "${VERSION_JSON}" major)
string(JSON VERSION_MINOR GET "${VERSION_JSON}" minor)
string(JSON VERSION_PATCH GET "${VERSION_JSON}" patch)

project(glokite
    VERSION "${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH}"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GLFW configuration
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)

# GLM configuration
set(GLM_BUILD_LIBRARY OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)

# External dependencies
add_subdirectory(external/glfw)
add_subdirectory(external/glad)
add_subdirectory(external/glm)
add_subdirectory(external/stb_image)

# Application sources
set(SOURCES
    src/main.cpp
    src/application.cpp
    src/glfwruntime.cpp
    src/windowfactory.cpp
    src/window.cpp
    src/textfilereader.cpp
    src/image.cpp
    src/imagereader.cpp
    src/camera2d.cpp
    src/cameracontroller.cpp
    src/render/rendermanager.cpp
    src/render/tilerenderer.cpp
)

# Code generation
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(GENERATED_DIR
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
)

# Shader generation
set(SHADERS_SOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)

set(SHADERS_GENERATED_HEADER
    "${GENERATED_DIR}/shaders.hpp"
)

add_custom_target(generate_shaders
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_shaders.py"
        --source "${SHADERS_SOURCE_DIR}"
        --output "${SHADERS_GENERATED_HEADER}"

    BYPRODUCTS
        "${SHADERS_GENERATED_HEADER}"

    COMMENT "Generating embedded GLSL shaders"

    VERBATIM
)

# Version generation
set(VERSION_GENERATED_HEADER
    "${GENERATED_DIR}/version.hpp"
)

add_custom_target(generate_version
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_version.py"
        --source "${VERSION_SOURCE_FILE}"
        --output "${VERSION_GENERATED_HEADER}"

    BYPRODUCTS
        "${VERSION_GENERATED_HEADER}"

    COMMENT "Generating version header"

    VERBATIM
)

# Application target
add_executable(${PROJECT_NAME}
    ${SOURCES}
)

# Prevent GLAD and GLFW header inclusion conflicts
target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        GLFW_INCLUDE_NONE
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${GENERATED_DIR}"
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
        glad
        glm::glm
        stb::image
)

# Generated header dependencies
add_dependencies(${PROJECT_NAME}
    generate_shaders
    generate_version
)