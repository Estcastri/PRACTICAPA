#include "MaterialModelLoader.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
using namespace std;

void MaterialModelLoader::loadMaterials(string fileName)
{
    string materialName;
    string line;
    string fullFileName = this->GetModelsFolder() + fileName;

    ifstream materialFile(fullFileName);
    if (materialFile.is_open())
    {
        while (getline(materialFile, line))
        {
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;

            if (line.find("newmtl") != string::npos)
            {
                vector<string> lineInfo = split(line);
                materialName = lineInfo[1];
                this->materials[materialName] = Material(this->GetModelsFolder());
            }
            else
            {
                this->materials[materialName].ParseLine(line);
            }
        }
        materialFile.close();
    }
    else
    {
        throw runtime_error("Error opening file: " + fullFileName + " in MaterialModelLoader::loadMaterials()");
    }
}

void MaterialModelLoader::LoadModel(const string& filePath)
{
    try
    {
        ifstream objFile(filePath);
        if (objFile.is_open())
        {
            string line;
            while (getline(objFile, line))
            {
                if (line.find("mtllib") != string::npos)
                {
                    vector<string> lineInfo = split(line);
                    this->loadMaterials(lineInfo[1]);
                }
                else if (line.find("usemtl") != string::npos)
                {
                    vector<string> lineInfo = split(line);
                    this->currentMaterial = lineInfo[1];
                }
                else if (line[0] == 'v' && line[1] == 'n')
                {
                    Vector3D normal = this->parseObjLineToVector3D(line);
                    this->GetNormals().push_back(normal);  // <-- use getter
                }
                else if (line[0] == 'v')
                {
                    Vector3D vertex = this->parseObjLineToVector3D(line);
                    this->calcBoundaries(vertex);
                    this->GetVertexes().push_back(vertex);  // <-- use getter
                }
                else if (line[0] == 'f')
                {
                    MaterialTriangle triangle = this->parseObjMaterialTriangle(line);
                    if (this->materials.find(this->currentMaterial) != this->materials.end())
                    {
                        triangle.SetMaterial(this->materials[this->currentMaterial]);
                    }
                    this->materialModel.AddMaterialTriangle(this->center(triangle));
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
        cout << "Excepción al procesar el archivo: " << filePath << endl;
        cout << ex.what() << endl;
    }
}

MaterialTriangle MaterialModelLoader::parseObjMaterialTriangle(const string& line)
{
    Triangle triangle = this->parseObjMaterialTriangle(line);
    MaterialTriangle materialTriangle(triangle);
    return materialTriangle;
}

MaterialTriangle MaterialModelLoader::center(MaterialTriangle triangle)
{
    Vector3D modelCenter(
        this-> GetMinX()+ this->getWidth() / 2.0,
        this->GetMinY() + this->getHeight() / 2.0,
        this->GetMinZ() + this->getLength() / 2.0);

    MaterialTriangle centeredTriangle(
        triangle.GetVertex0() - modelCenter,
        triangle.GetVertex1() - modelCenter,
        triangle.GetVertex2() - modelCenter,
        triangle.GetNormal0(),
        triangle.GetNormal1(),
        triangle.GetNormal2());
    centeredTriangle.SetMaterial(triangle.GetMaterial());
    return centeredTriangle;
}

void MaterialModelLoader::Clear()
{
    this->GetVertexes().clear();
    this->GetNormals().clear();
    this->SetMaxX(0);
    this->SetMaxY(0);
    this->SetMaxZ(0);
    this->SetMinX(0);
    this->SetMinY(0);
    this->SetMinZ(0);
    this->materialModel.Clear();
}