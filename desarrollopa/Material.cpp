#include "Material.h"
#include "Color.h"
#include "Vector3D.h"
#include "Utils.h"
#include <string>
#include <vector>
#include <iostream>
using namespace std;

void Material::ParseLine(string line)
{
    vector<string> lineInfo = split(line, ' ');
    if (lineInfo.size() < 2) return;

    if (lineInfo[0] == "Ns") this->SetSpecularExponent(stof(lineInfo[1]));
    else if (lineInfo[0] == "Ka") this->SetAmbientColor(Color(stof(lineInfo[1]), stof(lineInfo[2]), stof(lineInfo[3]), 1.0f));
    else if (lineInfo[0] == "Kd") this->SetDiffuseColor(Color(stof(lineInfo[1]), stof(lineInfo[2]), stof(lineInfo[3]), 1.0f));
    else if (lineInfo[0] == "Ks") this->SetSpecularColor(Color(stof(lineInfo[1]), stof(lineInfo[2]), stof(lineInfo[3]),1.0f));
    else if (lineInfo[0] == "Ke") this->SetEmissiveCoeficient(Vector3D(stof(lineInfo[1]), stof(lineInfo[2]), stof(lineInfo[3])));
    else if (lineInfo[0] == "Ni") this->SetIndexOfRefraction(stof(lineInfo[1]));
    else if (lineInfo[0] == "d") this->SetDissolved(stof(lineInfo[1]));
    else if (lineInfo[0] == "Tf") this->SetTransmissionFilterColor(Color(stof(lineInfo[1]), stof(lineInfo[2]), stof(lineInfo[3]),1.0f));
}