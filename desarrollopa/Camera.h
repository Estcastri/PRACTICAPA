#pragma once
#include "Solid.h"
class Camera : public Solid
{
private:

public:
	Camera(Vector3D positionArgument = Vector3D()) :  Solid(positionArgument) {}

	virtual void ProcessMouseMovement(int x, int y) {}
	virtual void ProcessKeyPressed(unsigned char key, int px, int py) {}
	void Render();
};

