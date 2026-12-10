#pragma once
#include <vector>
#include "Solid.h"
#include "Camera.h"
#include "FirstPersonCamera.h"
#include "Cuboid.h"
#include <iostream>

using namespace std;

class Scene
{
private:
	vector<Solid*> gameObjects;
	Camera* camera;
	Vector3D boundary;
	bool drawBoundary;
	void checkBoundary();
	void renderBoundary();
	Vector3D gravity;
	bool useFirstPersonCamera;

protected:
	void checkBoundary(Solid*);

public:

	Scene(bool useFirstPersonCamera = false, Vector3D boundaryArgument = Vector3D(14, 7, 4), bool drawBoundary = false)
		: gameObjects(),
		camera(nullptr),
		boundary(boundaryArgument),
		drawBoundary(drawBoundary),
		gravity(0, -0.04f, 0),
		useFirstPersonCamera(useFirstPersonCamera)
	{
		if (useFirstPersonCamera)
		{
			camera = new FirstPersonCamera();
		}
		else
		{
			camera = new Camera();
		}
		camera->SetPosition(Vector3D(boundary.GetX() / 2, boundary.GetY() / 2, boundary.GetZ() * 4));
	}

	~Scene()
	{
		for (Solid* obj : gameObjects)
		{
			delete obj;
		}
		delete camera;
		camera = nullptr;
	}


	inline Vector3D GetBoundary() const { return this->boundary; }
	inline bool GetDrawBoundary() const { return this->drawBoundary; }
	inline void SetDrawBoundary(bool drawBoundaryToSet) { this->drawBoundary = drawBoundaryToSet; }

	inline Vector3D GetGravity() const { return this->gravity; }
	inline void SetGravity(const Vector3D gravityToSet) { this->gravity = gravityToSet; }

	void AddGameObject(Solid* gameObject);

	void Init();
	void Render();
	void Update(const float& time);
	void ProcessKeyPressed(unsigned char key, int px, int py);
	void ProcessMouseMovement(int x, int y);
	void ProcessMouseClicked(int button, int state, int x, int y);
};

