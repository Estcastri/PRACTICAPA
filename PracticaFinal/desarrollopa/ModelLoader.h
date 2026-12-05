#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_MODELLOADER_H
#define PRACTICASCLASE_MODELLOADER_H
#include "Model.h"
#include <string>
#include <fstream>
#include <sstream>
#include <exception>
#include <iostream>
#include <vector>

using namespace std;

class ModelLoader
{

private:
    Model model;
    float scale;

    float maxX, maxY, maxZ;
    float minX, minY, minZ;

    inline float getWidth() { return this->maxX - this->minX; }
    inline float getHeight() { return this->maxY - this->minY; }
    inline float getLength() { return this->maxZ - this->minZ; }

    vector<Vector3D> normals;
    vector<Vector3D> vertexes;

    Vector3D parseObjLineToVector3D(const string& line);
    void calcBoundaries(Vector3D vertex);
    Triangle parseObjLineToTriangle(const string& line);

public:
    ModelLoader() :maxX(0), maxY(0), maxZ(0), minX(0), minY(0), minZ(0)
    {
        this->scale = 1.0;
    }

    void LoadModel(const string& filePath);

    inline float GetScale() { return this->scale; }

    inline Model GetModel() { return this->model; }

};

#endif //PRACTICASCLASE_MODELLOADER_H
