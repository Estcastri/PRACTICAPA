cmake_minimum_required(VERSION 3.20)
project(PracticasClase)

set(CMAKE_CXX_STANDARD 17)

# Buscar OpenGL y GLUT nativos del sistema macOS
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(${GLUT_INCLUDE_DIR} ${OPENGL_INCLUDE_DIR})

add_executable(PracticasClase desarrollopa/main.cpp
        desarrollopa/Game.cpp
        desarrollopa/Game.h
        desarrollopa/Teapot.cpp
        desarrollopa/Teapot.h
        desarrollopa/Cube.cpp
        desarrollopa/Cube.h
        desarrollopa/Cuboid.cpp
        desarrollopa/Cuboid.h
        desarrollopa/Sphere.cpp
        desarrollopa/Sphere.h
        desarrollopa/Vector3D.cpp
        desarrollopa/Vector3D.h
        desarrollopa/Color.cpp
        desarrollopa/Color.h
        desarrollopa/Camera.cpp
        desarrollopa/Camera.h
        desarrollopa/Solid.cpp
        desarrollopa/Solid.h
        desarrollopa/Cylinder.cpp
        desarrollopa/Cylinder.h
        desarrollopa/Display.cpp
        desarrollopa/Display.h
        desarrollopa/Model.cpp
        desarrollopa/Model.h
        desarrollopa/ModelLoader.cpp
        desarrollopa/ModelLoader.h
        desarrollopa/Triangle.cpp
        desarrollopa/Triangle.h
        desarrollopa/Scene.cpp
        desarrollopa/Scene.h
        desarrollopa/Torus.cpp
        desarrollopa/Torus.h
)

# Enlazar las librerías nativas de Mac
target_link_libraries(PracticasClase ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES})
