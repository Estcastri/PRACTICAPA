#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_TEAPOT_H
#define PRACTICASCLASE_TEAPOT_H
#include "Solid.h"

class Teapot : public Solid
{
private:
	float size;

public:

	Teapot() : size(0.6), Solid() {}

	inline float GetSize() { return this->size; }
	void SetSize(float sizeToSet) { this->size = sizeToSet; }

	void Render();
};

#endif //PRACTICASCLASE_TEAPOT_H
