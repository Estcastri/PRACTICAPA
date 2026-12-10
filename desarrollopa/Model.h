#pragma once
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
	void Paint(Color color);

};

