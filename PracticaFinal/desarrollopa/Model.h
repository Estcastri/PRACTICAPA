#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_MODEL_H
#define PRACTICASCLASE_MODEL_H

#include "Solid.h"
#include <vector>
#include "Triangle.h"

using namespace std;

class Model : public Solid
{
private:
    vector<Triangle> triangles;

public:
    Model() {}

    void Render();

    void AddTriangle(Triangle triangle);
    void Clear();

};


#endif //PRACTICASCLASE_MODEL_H
