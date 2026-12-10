#include "Game.h"
#include <iostream>
#include <fstream>
#include "MaterialModelLoader.h"
#include "Utils.h"

void Game::Init()
{
	cout << "[GAME] Init..." << endl;
	
	Scene* mainScene = new(nothrow) Scene(true);
	mainScene->SetDrawBoundary(true);
	this->scenes.push_back(mainScene);
	this->activeScene = this->scenes[0];

	this->SetBasicScene();
	this->SetModelsScene();
	this->SetShipScene();
	this->SetFirstPersonScene();

	this->activeScene = this->scenes[0];

}

void Game::Render()
{
	this->activeScene->Render();
}

void Game::Update()
{
	milliseconds currentTime = duration_cast<milliseconds>(system_clock::now().time_since_epoch());

	if ((currentTime.count() - this->initialMilliseconds.count()) - this->lastUpdatedTime > UPDATE_PERIOD)
	{
		this->activeScene->Update(TIME_INCREMENT);
		this->lastUpdatedTime = currentTime.count() - this->initialMilliseconds.count();
		//cout << ">>>>>>> update ..." << endl;
	}
	else
	{
		//cout << "no update ..." << endl;
	}
}

void Game::ProcessKeyPressed(unsigned char key, int px, int py)
{
	if (key == '1' || key == '2' || key == '3' || key == '4')
	{
		int index = (key - '0') - 1;
		if (index < this->scenes.size())
		{
			this->activeScene = this->scenes[index];
		}
	}
	else if (key == 'k' || key == 'K')
	{
		float randomRed = (rand() % 100)/100.0;
		float randomGreen = (rand() % 100) / 100.0;
		float randomBlue = (rand() % 100) / 100.0;

		Sphere* sphere1 = new Sphere();
		sphere1->SetPosition(Vector3D(0.0, 4.0, 0.0));
		sphere1->SetColor(Color(randomRed, randomGreen, randomBlue, 0.8f));
		sphere1->SetSpeed(Vector3D(0.02, 0.03, 0.02));
		sphere1->SetIsAffectedByGravity(true);
		this->activeScene->AddGameObject(sphere1);
	}
	else if (key == 'm' || key == 'M')
	{
		cout << "Has pulsado m o M..." << endl;
		ModelLoader* loader = new ModelLoader();
		
		loader->LoadModel(modelPath("Heart.obj"));
		Model* model = new Model();
		*model = loader->GetModel();
		model->SetPosition(Vector3D(0.0, 4.0, 1.0));
		model->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model->Paint(Color(0.9, 0.1, 0.1, 1));
		this->activeScene->AddGameObject(model);

		loader->Clear();
		
		loader->LoadModel(modelPath("Diamond.obj"));
		Model* model2 = new Model();
		*model2 = loader->GetModel();
		model2->SetPosition(Vector3D(3.0, 4.0, 1.0));
		model2->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model2->Paint(Color(0.1, 0.2, 0.7, 1));
		this->activeScene->AddGameObject(model2);

		loader->Clear();

		loader->LoadModel(modelPath("impleCoin.obj"));
		Model* model3 = new Model();
		*model3 = loader->GetModel();
		model3->SetPosition(Vector3D(3.0, 6.0, 1.0));
		model3->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model3->Paint(Color(0.9, 0.9, 0.1, 1));
		this->activeScene->AddGameObject(model3);

	}
	else if (key == 'p' || key == 'P')
	{
		Vector3D vector1(7.2f, 3.0f, 4.5f);
		Vector3Di vectorEntero(1, 2, 3);

		Vector3Di enteroProducto = vectorEntero * 3;
		cout << "Con enteros: " << enteroProducto.GetX() << ", " << enteroProducto.GetY() << ", " << enteroProducto.GetZ() << endl;

		Vector3D floatProducto = vector1 * 3.7;
		cout << "Con float: " << floatProducto.GetX() << ", " << floatProducto.GetY() << ", " << floatProducto.GetZ() << endl;
	}
	else if (key == 't' || key == 'T')
	{
		Text* text = new Text("Mensaje de texto");
		text->SetPosition(Vector3D(3.0, 3.0, 1.0));
		text->SetColor(Color(0, 0, 0, 1));
		text->SetSpeed(Vector3D(0.04, 0, 0.0));
		this->activeScene->AddGameObject(text);
	}
	else
	{
		this->activeScene->ProcessKeyPressed(key, px, py);
	}
}

void Game::ProcessMouseClicked(int button, int state, int x, int y)
{
	cout << "[GAME] Click:" << button << endl;
}

void Game::ProcessMouseMovement(int x, int y)
{
	cout << "[GAME] Movement:" << x << ", " << y << endl;
	this->activeScene->ProcessMouseMovement(x, y);
}

void Game::SetBasicScene()
{
	Scene* basicScene = new(nothrow) Scene();

	//ejemplos con elementos geom�tricos
	Teapot* teapot = new Teapot();
	teapot->SetPosition(Vector3D(1, 1, 1));
	teapot->SetOrientation(Vector3D(30, -60, -10));
	teapot->SetOrientationSpeed(Vector3D(3, 2, 1));
	teapot->SetSpeed(Vector3D(0.01, 0.02, 0.03));
	teapot->SetColor(Color(0.8, 0.2, 0.2, 1));
	basicScene->AddGameObject(teapot);

	Cube* cube = new Cube();
	cube->SetPosition(Vector3D(2, 2, 2));
	cube->SetOrientation(Vector3D(40, -50, -20));
	cube->SetOrientationSpeed(Vector3D(3, 0, 1));
	cube->SetSpeed(Vector3D(0.1, 0, 0));
	cube->SetColor(Color(0.2, 0.8, 0.2, 1));
	basicScene->AddGameObject(cube);

	Cuboid* cuboid = new Cuboid();
	cuboid->SetPosition(Vector3D(3, 3, 3));
	cuboid->SetOrientation(Vector3D(60, -90, 20));
	cuboid->SetOrientationSpeed(Vector3D(4, 2, 0));
	cuboid->SetSpeed(Vector3D(0, 0.001, 0));
	cuboid->SetColor(Color(0.2, 0.2, 0.8, 1));
	basicScene->AddGameObject(cuboid);

	Torus* torus = new Torus();
	torus->SetPosition(Vector3D(4, 4, 4));
	torus->SetOrientation(Vector3D(10, -20, -30));
	torus->SetOrientationSpeed(Vector3D(1, 0, 0));
	torus->SetSpeed(Vector3D(0, 0, 0.1));
	torus->SetColor(Color(0.8, 0.8, 0.2, 1));
	basicScene->AddGameObject(torus);

	Cylinder* cylinder = new Cylinder();
	cylinder->SetPosition(Vector3D(5, 5, 5));
	cylinder->SetOrientation(Vector3D(80, -10, 30));
	cylinder->SetOrientationSpeed(Vector3D(1, 1, 1));
	cylinder->SetSpeed(Vector3D(0.01, 0.01, 0.01));
	cylinder->SetColor(Color(0.2, 0.8, 0.8, 1));
	basicScene->AddGameObject(cylinder);

	this->scenes.push_back(basicScene);
}

void Game::SetModelsScene()
{
	//ejercicio de modelos:
	Scene* modelsScene = new(nothrow) Scene();

	ModelLoader* loader = new ModelLoader();

	Model* star = new Model();
	loader->LoadModel(modelPath("Star.obj"));
	*star = loader->GetModel();
	star->SetPosition(Vector3D(1, 1, 1));
	star->SetOrientation(Vector3D(30, -60, -10));
	star->SetOrientationSpeed(Vector3D(0.3, 0.2, 0.1));
	star->SetSpeed(Vector3D(0.01, 0.02, 0.03));
	star->Paint(Color(0.2, 0.5, 0.1, 1));
	modelsScene->AddGameObject(star);
	loader->Clear();

	Model* bolt = new Model();
	loader->LoadModel(modelPath("Bolt.obj"));
	*bolt = loader->GetModel();
	bolt->SetPosition(Vector3D(2, 2, 2));
	bolt->SetOrientation(Vector3D(40, -50, -20));
	bolt->SetOrientationSpeed(Vector3D(0.3, 0, 0.1));
	bolt->SetSpeed(Vector3D(0.1, 0, 0));
	bolt->Paint(Color(0.3, 0.3, 0.8, 1));
	modelsScene->AddGameObject(bolt);
	loader->Clear();

	Model* gearCoin = new Model();
	loader->LoadModel(modelPath("GearCoin.obj"));
	*gearCoin = loader->GetModel();
	gearCoin->SetPosition(Vector3D(3, 3, 3));
	gearCoin->SetOrientation(Vector3D(60, -90, 20));
	gearCoin->SetOrientationSpeed(Vector3D(4, 2, 0));
	gearCoin->SetSpeed(Vector3D(0, 0.1, 0));
	gearCoin->Paint(Color(0.6, 0.1, 0.4, 1));
	modelsScene->AddGameObject(gearCoin);
	loader->Clear();

	Model* heart = new Model();
	loader->LoadModel(modelPath("Heart.obj"));
	*heart = loader->GetModel();
	heart->SetPosition(Vector3D(4, 4, 4));
	heart->SetOrientationSpeed(Vector3D(0, 1, 0));
	heart->Paint(Color(0.6, 0.3, 0.3, 1));
	modelsScene->AddGameObject(heart);
	loader->Clear();

	Model* diamond = new Model();
	loader->LoadModel(modelPath("SmallDiamond.obj"));
	*diamond = loader->GetModel();
	diamond->SetPosition(Vector3D(5, 5, 5));
	diamond->SetOrientation(Vector3D(80, -10, 30));
	diamond->SetOrientationSpeed(Vector3D(1, 1, 1));
	diamond->SetSpeed(Vector3D(0.01, 0.01, 0.01));
	diamond->Paint(Color(0.6, 0.6, 0.7, 1));
	modelsScene->AddGameObject(diamond);
	loader->Clear();

	Text* text = new Text("Usando la clase Text...");
	text->SetColor(Color(0.4, 0.4, 0.8, 1));
	text->SetSpeed(Vector3D(0.0, 0.05, 0.0));
	modelsScene->AddGameObject(text);

	MaterialModelLoader materialLoader(MODELS_DIR);
	materialLoader.LoadModel(modelPath("Taxi.obj"));
	MaterialModel* taxi = new MaterialModel(materialLoader.GetMaterialModel());
	taxi->SetPosition(Vector3D(7, 1, 2));
	taxi->SetOrientation(Vector3D(0, 45, 0));
	taxi->SetOrientationSpeed(Vector3D(0, 1, 0));
	modelsScene->AddGameObject(taxi);

	this->scenes.push_back(modelsScene);
	delete loader;
}

void Game::SetShipScene()
{
	Scene* shipScene = new(nothrow) Scene(true);

	ModelLoader* loader = new ModelLoader();

	Model* ship = new Model();
	loader->LoadModel(modelPath("Spaceship4.obj"));
	*ship = loader->GetModel();
	ship->SetPosition(Vector3D(shipScene->GetBoundary().GetX() / 2, 0, 0));
	ship->SetOrientation(Vector3D(10, 180, 0));
	ship->Paint(Color(0.9, 0.9, 0.9, 1));
	shipScene->AddGameObject(ship);
	loader->Clear();

	Cuboid* cuboid2 = new Cuboid();
	cuboid2->SetPosition(Vector3D(0, 0, 0));
	cuboid2->SetOrientation(Vector3D(0, 0, 0));
	cuboid2->SetHeight(0.1);
	cuboid2->SetWidth(100);
	cuboid2->SetLength(0.1);
	cuboid2->SetColor(Color(0.3, 0.3, 0.3, 1));
	shipScene->AddGameObject(cuboid2);

	Cuboid* cuboid3 = new Cuboid();
	cuboid3->SetPosition(Vector3D(shipScene->GetBoundary().GetX(), 0, 0));
	cuboid3->SetOrientation(Vector3D(0, 0, 0));
	cuboid3->SetHeight(0.1);
	cuboid3->SetWidth(100);
	cuboid3->SetLength(0.1);
	cuboid3->SetColor(Color(0.3, 0.3, 0.3, 1));
	shipScene->AddGameObject(cuboid3);

	this->scenes.push_back(shipScene);
}

void Game::SetFirstPersonScene()
{
	Scene* firstPersonScene = new(nothrow) Scene(true);

	Cuboid* cuboid2 = new Cuboid();
	cuboid2->SetPosition(Vector3D(0, 0, 0));
	cuboid2->SetOrientation(Vector3D(0, 0, 0));
	cuboid2->SetHeight(0.1);
	cuboid2->SetWidth(100);
	cuboid2->SetLength(0.1);
	cuboid2->SetColor(Color(0.3, 0.3, 0.3,1));
	firstPersonScene->AddGameObject(cuboid2);

	Cuboid* cuboid3 = new Cuboid();
	cuboid3->SetPosition(Vector3D(8, 0, 0));
	cuboid3->SetOrientation(Vector3D(0, 0, 0));
	cuboid3->SetHeight(0.1);
	cuboid3->SetWidth(100);
	cuboid3->SetLength(0.1);
	cuboid3->SetColor(Color(0.3, 0.3, 0.3, 1));
	firstPersonScene->AddGameObject(cuboid3);

	this->scenes.push_back(firstPersonScene);

}
