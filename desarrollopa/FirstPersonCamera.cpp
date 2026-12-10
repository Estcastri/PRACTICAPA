#include "FirstPersonCamera.h"

Vector3D FirstPersonCamera::calcSpeedVector()
{
	float yOrientation = degToRad(this->GetOrientation().GetY());
	float xOrientation = degToRad(this->GetOrientation().GetX());

	//Flying camera
	float xComponent = sin(yOrientation) * cos(xOrientation);
	float yComponent = -sin(xOrientation);
	float zComponent = -cos(yOrientation) * cos(xOrientation);

	//Walking camera
	//float xComponent = sin(yOrientation);
	//float yComponent = 0;
	//float zComponent = -cos(yOrientation);

	Vector3D speedVector = { xComponent, yComponent, zComponent };
	return speedVector;


}

void FirstPersonCamera::Update(const float& time)
{
	this->SetSpeed(this->calcSpeedVector());
	Camera::Update(time, Vector3D());
}

void FirstPersonCamera::ProcessMouseMovement(int x, int y)
{
	cout << "[FPC] Movement:" << x << ", " << y << endl;

	if (this->GetMouseX() >= 0 && this->GetMouseY() >= 0)
	{
		Vector3D orientation = this->GetOrientation() + Vector3D(y - this->GetMouseY(), x - this->GetMouseX(), 0);
		this->SetOrientation(orientation);
	}
	this->SetMouseX(x);
	this->SetMouseY(y);
}

void FirstPersonCamera::ProcessKeyPressed(unsigned char key, int px, int py)
{
	switch (key)
	{
	case 'w':
	case 'W':
		this->Update(this->cameraStep);
		break;
	case 's':
	case 'S':
		this->Update(-1 * this->cameraStep);
		break;
	}
}