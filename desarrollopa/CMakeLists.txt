cmake_minimum_required(VERSION 3.16...4.3)
project(desarrollopa LANGUAGES CXX)

# ---- C++ standard ---------------------------------------------------------
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # fail instead of silently using an older standard
set(CMAKE_CXX_EXTENSIONS OFF)         # -std=c++14, not gnu++14: code that builds here builds on MSVC/Clang

# ---- Dependencies ---------------------------------------------------------
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(Threads REQUIRED)

# ---- Executable -----------------------------------------------------------
add_executable(desarrollopa
        Camera.cpp
        Camera.h
        Color.cpp
        Color.h
        Cube.cpp
        Cube.h
        Cuboid.cpp
        Cuboid.h
        Cylinder.cpp
        Cylinder.h
        desarrollopa.cpp
        Display.cpp
        Display.h
        FirstPersonCamera.cpp
        FirstPersonCamera.h
        Game.cpp
        Game.h
        GLIncludes.h
        Material.cpp
        Material.h
        MaterialModel.cpp
        MaterialModel.h
        MaterialModelLoader.cpp
        MaterialModelLoader.h
        MaterialTriangle.cpp
        MaterialTriangle.h
        Model.cpp
        Model.h
        ModelLoader.cpp
        ModelLoader.h
        Scene.cpp
        Scene.h
        Solid.cpp
        Solid.h
        Sphere.cpp
        Sphere.h
        Teapot.cpp
        Teapot.h
        Text.cpp
        Text.h
        Torus.cpp
        Torus.h
        Triangle.cpp
        Triangle.h
        Utils.h
        Vector3D.cpp
        Vector3D.h)

target_include_directories(desarrollopa PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Imported targets carry the right library names, include dirs and
# frameworks for each OS (GLU on Linux, glu32 on Windows, OpenGL.framework on macOS).
target_link_libraries(desarrollopa PRIVATE
        OpenGL::GL
        OpenGL::GLU
        GLUT::GLUT
        Threads::Threads)

# ---- Paths and per-platform settings --------------------------------------
# Absolute path to the models, valid whatever the working directory is.
target_compile_definitions(desarrollopa PRIVATE
        MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../3dModels/")

if(APPLE)
    # Apple deprecated OpenGL/GLUT; it still works, this just hides the warnings.
    target_compile_definitions(desarrollopa PRIVATE GL_SILENCE_DEPRECATION)
endif()

if(MSVC)
    # NOMINMAX: stop <windows.h> (included by the GLUT headers) from defining min/max macros
    # /utf-8:   read sources as UTF-8 (accents in comments/strings, paths like "Pérez")
    target_compile_definitions(desarrollopa PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
    target_compile_options(desarrollopa PRIVATE /W4 /utf-8)
else()
    target_compile_options(desarrollopa PRIVATE -Wall -Wextra)
endif()