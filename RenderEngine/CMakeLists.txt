cmake_minimum_required(VERSION 3.20)
project(RenderEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
# Requires the Vulkan SDK to be installed (sets VULKAN_SDK env var / registry
# key on Windows). Get it from https://vulkan.lunarg.com/
find_package(Vulkan REQUIRED)

# GLFW is fetched automatically so you don't need to vendor it manually.
# Later we'll add VMA, EnTT, glm, etc. the same way.
include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
# Globbing from the project root now that there's no src/ wrapper folder.
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# Exclude anything CMake generates into the build directory, in case someone
# builds in-source or the build folder lives alongside CMakeLists.txt.
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "${CMAKE_BINARY_DIR}.*")

add_executable(RenderEngine ${ENGINE_SOURCES})

target_include_directories(RenderEngine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(RenderEngine PRIVATE glfw Vulkan::Vulkan)

# Mirrors the on-disk folder structure as Solution Explorer filters in VS
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${ENGINE_SOURCES})

# Put the exe somewhere predictable regardless of generator/config
set_target_properties(RenderEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)