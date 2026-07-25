cmake_minimum_required(VERSION 3.20)

project(
    BlackHoleSimulator
    VERSION 0.1.0
    DESCRIPTION "A modern C++20 Black Hole Simulator"
    LANGUAGES C CXX
)

# # ---------------------------------------------------------------------------
# # Dependencies
# # ---------------------------------------------------------------------------

# include(FetchContent)

# find_package(glfw3 REQUIRED)

# FetchContent_Declare(
#     glad
#     GIT_REPOSITORY https://github.com/Dav1dde/glad.git
#     GIT_TAG v2.0.8
# )

# FetchContent_MakeAvailable(glad)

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
# GLAD
# ---------------------------------------------------------------------------

add_library(glad
    third_party/glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        third_party/glad/include
)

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
        third_party/glad/include
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
        glad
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
# )tree