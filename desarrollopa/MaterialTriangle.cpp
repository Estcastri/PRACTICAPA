#include "MaterialTriangle.h"
#include "GLIncludes.h"

void MaterialTriangle::Render() {
    glDisable(GL_COLOR_MATERIAL);
    this->useMaterial();

    glBegin(GL_TRIANGLES);
    glNormal3f(this->GetNormal0().GetX(), this->GetNormal0().GetY(), this->GetNormal0().GetZ());
    glVertex3f(this->GetVertex0().GetX(), this->GetVertex0().GetY(), this->GetVertex0().GetZ());

    glNormal3f(this->GetNormal1().GetX(), this->GetNormal1().GetY(), this->GetNormal1().GetZ());
    glVertex3f(this->GetVertex1().GetX(), this->GetVertex1().GetY(), this->GetVertex1().GetZ());

    glNormal3f(this->GetNormal2().GetX(), this->GetNormal2().GetY(), this->GetNormal2().GetZ());
    glVertex3f(this->GetVertex2().GetX(), this->GetVertex2().GetY(), this->GetVertex2().GetZ());
    glEnd();
}

void MaterialTriangle::useMaterial()
{
    float MatAmbient[] = {
        this->material.GetAmbientColor().GetRed(),
        this->material.GetAmbientColor().GetGreen(),
        this->material.GetAmbientColor().GetBlue(),
        1.0f
    };
    float MatDiffuse[] = {
        this->material.GetDiffuseColor().GetRed(),
        this->material.GetDiffuseColor().GetGreen(),
        this->material.GetDiffuseColor().GetBlue(),
        1.0f
    };
    float MatSpecular[] = {
        this->material.GetSpecularColor().GetRed(),
        this->material.GetSpecularColor().GetGreen(),
        this->material.GetSpecularColor().GetBlue(),
        0.1f
    };
    float MatShininess = 60;
    float black[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, MatAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, MatDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, MatSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, MatShininess);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
}