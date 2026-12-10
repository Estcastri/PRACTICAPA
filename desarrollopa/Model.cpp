#include "Model.h"


void Model::AddTriangle(Triangle triangleToAdd)
{
	this->triangles.push_back(triangleToAdd);
}

void Model::Clear()
{
	this->triangles.clear();
}

void Model::Render()
{
	glPushMatrix();

	glTranslatef(this->GetPosition().GetX(), this->GetPosition().GetY(), this->GetPosition().GetZ());
	//glColor4f(this->GetColor().GetRed(), this->GetColor().GetGreen(), this->GetColor().GetBlue(), this->GetColor().GetAlpha());
	glRotatef(this->GetOrientation().GetX(), 1.0, 0.0, 0.0);
	glRotatef(this->GetOrientation().GetY(), 0.0, 1.0, 0.0);
	glRotatef(this->GetOrientation().GetZ(), 0.0, 0.0, 1.0);

	for (Triangle triangle : this->triangles)
	{
		triangle.Render();
	}

	glPopMatrix();
}

void Model::Paint(Color color)
{
	this->SetColor(color);
	for (Triangle& triangle : this->triangles)
	{
		triangle.SetColor0(color);
		triangle.SetColor1(color);
		triangle.SetColor2(color);
	}
}