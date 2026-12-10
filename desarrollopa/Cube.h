#pragma once
#include "Solid.h"

class Cube : public Solid
{
private:

	float size;

public:

	Cube() : Solid()
	{
		this->size = 1.0;
	}

	inline float GetSize() { return this->size; }
	void SetSize(float sizeToSet) { this->size = sizeToSet; }

	void Render();

};

