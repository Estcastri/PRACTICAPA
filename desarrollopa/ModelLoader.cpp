#include "ModelLoader.h"
#include <cmath>
void ModelLoader::LoadModel(const string& filePath)
{
	try
	{
		ifstream objFile(filePath);
		if (objFile.is_open())
		{
			string line;
			while (getline(objFile, line))
			{
				if (line[0] == 'v' && line[1] == 'n')
				{
					//tratar normal
					Vector3D normal = this->parseObjLineToVector3D(line);
					this->normals.push_back(normal);
				}
				else if (line[0] == 'v')
				{
					//tratar v�rtice
					Vector3D vertex = this->parseObjLineToVector3D(line);
					this->calcBoundaries(vertex);
					this->vertexes.push_back(vertex);
				}
				else if (line[0] == 'f')
				{
					//tratar tri�ngulo
					Triangle triangle = this->parseObjLineToTriangle(line);
					this->model.AddTriangle(this->center(triangle));
				}
			}
			objFile.close();
		}
		else
		{
			cout << "No se ha podido abrir el archivo: " << filePath << endl;
		}
	}
	catch (exception& ex)
	{
		cout << "Excepci�n al procesar el archivo: " << filePath << endl;
		cout << ex.what() << endl;
	}
}

Vector3D ModelLoader::parseObjLineToVector3D(const string& line)
{
	//vn -0.9924 -0.1230 0.0000
	//vn 0.0000 0.3603 -0.9328
	//v -0.319239 0.641907 0.834330
	//v -0.357437 0.950120 1.029771
	
	float xCoord, yCoord, zCoord;
	string lineId;
	
	istringstream stringStream(line);
	
	stringStream >> lineId >> xCoord >> yCoord >> zCoord;

	Vector3D calculatedVector(xCoord, yCoord, zCoord);

	return calculatedVector * this->GetScale();
}

void ModelLoader::calcBoundaries(Vector3D vertex)
{
	//if (vertex.GetX() > this->maxX) this->maxX = vertex.GetX();
	this->maxX = fmax(this->maxX, vertex.GetX());
	this->maxY = fmax(this->maxY, vertex.GetY());
	this->maxZ = fmax(this->maxZ, vertex.GetZ());

	this->minX = fmin(this->minX, vertex.GetX());
	this->minY = fmin(this->minY, vertex.GetY());
	this->minZ = fmin(this->minZ, vertex.GetZ());
}

Triangle ModelLoader::parseObjLineToTriangle(const string& line)
{
	//f 4//1 1//1 2//1
	//f 8//2 3//2 4//2

	char c;
	int indexVertex0, indexVertex1, indexVertex2;
	int indexNormal0, indexNormal1, indexNormal2;

	istringstream stringStream(line);
	stringStream >> c;
	stringStream >> indexVertex0 >> c >> c >> indexNormal0;
	stringStream >> indexVertex1 >> c >> c >> indexNormal1;
	stringStream >> indexVertex2 >> c >> c >> indexNormal2;

	Vector3D vertex0 = this->vertexes[indexVertex0 - 1];
	Vector3D vertex1 = this->vertexes[indexVertex1 - 1];
	Vector3D vertex2 = this->vertexes[indexVertex2 - 1];

	Vector3D normal = this->normals[indexNormal0 - 1];

	Triangle parsedTriangle(vertex0, vertex1, vertex2, normal, normal, normal);
	return parsedTriangle;

}


Triangle ModelLoader::center(Triangle triangle)
{
	Vector3D modelCenter(
		this->minX + this->getWidth() / 2.0,
		this->minY + this->getHeight() / 2.0,
		this->minZ + this->getLength() / 2.0);

	Triangle centeredTriangle(
		triangle.GetVertex0() - modelCenter,
		triangle.GetVertex1() - modelCenter,
		triangle.GetVertex2() - modelCenter,
		triangle.GetNormal0(),
		triangle.GetNormal1(),
		triangle.GetNormal2());

	return centeredTriangle;
}

void ModelLoader::Clear()
{
	this->vertexes.clear();
	this->normals.clear();
	this->minX = 0;
	this->maxX = 0;
	this->minY = 0;
	this->maxY = 0;
	this->minZ = 0;
	this->maxZ = 0;
	this->model.Clear();
}
