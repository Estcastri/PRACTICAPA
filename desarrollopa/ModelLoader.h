#pragma once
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

	vector<Vector3D> normals;
	vector<Vector3D> vertexes;


protected:
	Vector3D parseObjLineToVector3D(const string& line);
	void calcBoundaries(Vector3D vertex);
	Triangle parseObjLineToTriangle(const string& line);

	Triangle center(Triangle triangle);

	inline vector<Vector3D>& GetNormals() { return this->normals; }
	inline vector<Vector3D>& GetVertexes() { return this->vertexes; }

	inline float getWidth() { return this->maxX - this->minX; }
	inline float getHeight() { return this->maxY - this->minY; }
	inline float getLength() { return this->maxZ - this->minZ; }

	inline float GetMinX() const { return this->minX; }
	inline float GetMinY() const { return this->minY; }
	inline float GetMinZ() const { return this->minZ; }
	inline float GetMaxX() const { return this->maxX; }
	inline float GetMaxY() const { return this->maxY; }
	inline float GetMaxZ() const { return this->maxZ; }

	inline void SetMaxX(float val) { this->maxX = val; }
	inline void SetMaxY(float val) { this->maxY = val; }
	inline void SetMaxZ(float val) { this->maxZ = val; }
	inline void SetMinX(float val) { this->minX = val; }
	inline void SetMinY(float val) { this->minY = val; }
	inline void SetMinZ(float val) { this->minZ = val; }

public:
	ModelLoader(float scaleArgument = 1.0f) :maxX(0), maxY(0), maxZ(0), minX(0), minY(0), minZ(0)
	{
		this->scale = scaleArgument;
	}

	void LoadModel(const string& filePath);

	inline float GetScale() { return this->scale; }

	inline Model GetModel() { return this->model; }

	void Clear();

};

