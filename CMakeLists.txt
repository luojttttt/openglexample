cmake_minimum_required(VERSION 3.10)
project(OpenGLDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Find GLFW, GLEW, ImGui, and Stb
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(Stb REQUIRED)

add_executable(gl_demo
    src/main.cpp
    src/imgui_backends/imgui_impl_glfw.cpp
    src/imgui_backends/imgui_impl_opengl3.cpp
)

# MSVC: use UTF-8 source and execution charset
if(MSVC)
    target_compile_options(gl_demo PRIVATE /utf-8)
    target_compile_definitions(gl_demo PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

target_include_directories(gl_demo PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/imgui_backends
    ${Stb_INCLUDE_DIR}
)

target_link_libraries(gl_demo
    OpenGL::GL
    glfw
    GLEW::GLEW
    imgui::imgui
)

# Copy shaders directory to build output (if needed later)
# For now, shaders are embedded in source code
