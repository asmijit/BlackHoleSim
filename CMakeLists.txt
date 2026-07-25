cmake_minimum_required(VERSION 3.20)

project(
    BlackHoleSimulator
    VERSION 0.1.0
    DESCRIPTION "A modern C++20 Black Hole Simulator"
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# C++ Standard
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Compiler Warnings
# ---------------------------------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------

find_package(glfw3 REQUIRED)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Application.cpp
    src/Window.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        include
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
)
# ---------------------------------------------------------------------------
# Output Directories
# ---------------------------------------------------------------------------

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# ---------------------------------------------------------------------------
# Future Dependencies
# ---------------------------------------------------------------------------
#
# find_package(OpenGL REQUIRED)
# find_package(glfw3 REQUIRED)
#
# target_link_libraries(${PROJECT_NAME}
#     PRIVATE
#         OpenGL::GL
#         glfw
# )