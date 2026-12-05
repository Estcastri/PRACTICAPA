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
    glPopMatrix();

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