#include "Text.h"

void Text::Render()
{
	glPushMatrix();
	glColor4f(GetColor().GetRed(), GetColor().GetGreen(), GetColor().GetBlue(), GetColor().GetAlpha());
	glTranslatef(GetPosition().GetX(), GetPosition().GetY(), GetPosition().GetZ());
	glRasterPos3d(0, 0, 0);
	for (char c : this->text)
	{
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
	}
	glPopMatrix();
}
