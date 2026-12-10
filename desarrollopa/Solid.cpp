#include "Solid.h"

void Solid::Update(const float& time, const Vector3D& gravity)
{
	if (this->GetIsAffectedByGravity())
	{
		this->SetSpeed(this->GetSpeed() + gravity);
	}

	this->position = this->position + this->speed*time;
	this->orientation = this->orientation + this->orientationSpeed*time;
}
