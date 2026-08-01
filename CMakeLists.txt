cmake_minimum_required(VERSION 3.20)

project(
    BlackHoleSimulator
    VERSION 0.1.0
    DESCRIPTION "A modern C++20 Black Hole Simulator"
    LANGUAGES C CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 3.3 REQUIRED)
find_package(glm REQUIRED)

add_library(glad STATIC
    third_party/glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        third_party/glad/include
)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Application.cpp
    src/Camera.cpp
    src/Mesh.cpp
    src/Renderer.cpp
    src/Shader.cpp
    src/Window.cpp
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        include
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
        glad
        glm::glm
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(${PROJECT_NAME}
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
    )
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# The renderer loads shaders relative to the executable's working directory.
# Copy them on every build so shader-only edits are immediately reflected.
add_custom_target(${PROJECT_NAME}_shaders ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
    COMMENT "Copying shader assets"
    VERBATIM
)

add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}_shaders)

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(DIRECTORY shaders/
    DESTINATION "${CMAKE_INSTALL_BINDIR}/shaders"
)
