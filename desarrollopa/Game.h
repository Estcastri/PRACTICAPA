#pragma once
#include "Teapot.h"
#include "Cube.h"
#include "Sphere.h"
#include "Display.h"
#include "Torus.h"
#include "Cylinder.h"
#include "Scene.h"
#include "Triangle.h"
#include "ModelLoader.h"
#include "Text.h"
#include <chrono>

using namespace std;
using namespace std::chrono;

class Game
{
private:
	const float TIME_INCREMENT = 1; //ms en tiempo de juego
	const long UPDATE_PERIOD = 1; //periodo en ms de actualización

	milliseconds initialMilliseconds;
	long lastUpdatedTime;

	Scene* activeScene;
	vector<Scene*> scenes;

public:

	Game() : activeScene(nullptr),
		initialMilliseconds(duration_cast<milliseconds>(system_clock::now().time_since_epoch())),
		lastUpdatedTime(0) {}

	void Init();
	void Render();
	void Update();
	void ProcessKeyPressed(unsigned char key, int px, int py);
	void ProcessMouseMovement(int x, int y);
	void ProcessMouseClicked(int button, int state, int x, int y);

	void SetBasicScene();
	void SetModelsScene();
	void SetShipScene();
	void SetFirstPersonScene();
};

