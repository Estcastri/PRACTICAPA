#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_CAMERA_H
#define PRACTICASCLASE_CAMERA_H


#include "Solid.h"
class Camera : public Solid
{
private:

public:
    Camera() {}

    void Render();
};


#endif //PRACTICASCLASE_CAMERA_H
