#pragma once
#include "GLIncludes.h"
#include "Vector3D.h"
#include "Color.h"

class Solid
{
private:
	Vector3D position;
	Color color;
	Vector3D speed;
	Vector3D orientation;
	Vector3D orientationSpeed;
	bool wired;
	bool isAffectedByGravity;

public:
	Solid(
		Vector3D positionArgument = Vector3D(),
		Color colorArgument = Color(),
		Vector3D speedArgument = Vector3D(),
		Vector3D orientationArgument = Vector3D(),
		Vector3D orientationSpeedArgument = Vector3D())
		: position(positionArgument),
		color(colorArgument),
		speed(speedArgument),
		orientation(orientationArgument),
		orientationSpeed(orientationSpeedArgument),
		wired(false),
		isAffectedByGravity(false)
	{}

	
	inline Vector3D GetPosition() { return this->position; }
	inline Vector3D GetSpeed() { return this->speed; }
	inline Vector3D GetOrientation() { return this->orientation; }
	inline Vector3D GetOrientationSpeed() { return this->orientationSpeed; }
	inline Color GetColor() { return this->color; }
	inline bool GetWired() const { return this->wired; }
	inline bool GetIsAffectedByGravity() const { return this->isAffectedByGravity; }


	inline void SetPosition(Vector3D coordsToSet) { this->position = coordsToSet; }
	inline void SetSpeed(const Vector3D& speedToSet) { this->speed = speedToSet; }
	inline void SetOrientation(Vector3D orientationToSet) { this->orientation = orientationToSet; }
	inline void SetOrientationSpeed(Vector3D orientationSpeedToSet) { this->orientationSpeed = orientationSpeedToSet; }
	inline void SetColor(Color colorToSet) { this->color = colorToSet; }
	inline void SetWired(const bool wiredToSet) { this->wired = wiredToSet; }
	inline void SetIsAffectedByGravity(const bool affectedToSet) { this->isAffectedByGravity = affectedToSet; }

	virtual void Render() = 0;
	virtual void Update(const float& time, const Vector3D& gravity);
};

