#include "Game.h"
#include <iostream>
#include <fstream>



void Game::Init()
{
    cout << "[GAME] Init..." << endl;
}

void Game::Render()
{
    this->mainScene.Render();
}

void Game::Update()
{
    //cout << "[GAME] Update..." << endl;
    this->mainScene.Update();
}

void Game::ProcessKeyPressed(unsigned char key, int px, int py)
{
    if (key == 'k' || key == 'K')
    {
        float randomRed = (rand() % 100)/100.0;
        float randomGreen = (rand() % 100) / 100.0;
        float randomBlue = (rand() % 100) / 100.0;

        Sphere* sphere1 = new Sphere();
        sphere1->SetPosition(Vector3D(0.0, 4.0, 0.0));
        sphere1->SetColor(Color(randomRed, randomGreen, randomBlue, 0.8f));
        sphere1->SetSpeed(Vector3D(0.02, 0.03, 0.02));
        this->mainScene.AddGameObject(sphere1);
    }
    else if (key == 't' || key == 'T')
    {
        Triangle* triangle1 = new Triangle();
        triangle1->SetVertex0(Vector3D(1, 1, 1));
        triangle1->SetVertex1(Vector3D(3, 1, 1));
        triangle1->SetVertex2(Vector3D(2, 3, 1));

        this->mainScene.AddGameObject(triangle1);
    }
    else if (key == 'm' || key == 'M')
    {
        cout << "Has pulsado m o M..." << endl;
        ModelLoader* loader = new ModelLoader();
        loader->LoadModel("../3dModels/heart.obj");
        Model* model = new Model();
        *model = loader->GetModel();
        model->SetPosition(Vector3D(0.0, 4.0, 0.0));
        this->mainScene.AddGameObject(model);
    }
    else if (key == 'p' || key == 'P')
    {
        Vector3D vector1(7.2, 3.0, 4.5);
        Vector3Di vectorEntero(1, 2, 3);

        Vector3Di enteroProducto = vectorEntero * 3;
        cout << "Con enteros: " << enteroProducto.GetX() << ", " << enteroProducto.GetY() << ", " << enteroProducto.GetZ() << endl;

        Vector3D floatProducto = vector1 * 3.7;
        cout << "Con float: " << floatProducto.GetX() << ", " << floatProducto.GetY() << ", " << floatProducto.GetZ() << endl;
    }
}

void Game::ProcessMouseClicked(int button, int state, int x, int y)
{
    cout << "[GAME] Click:" << button << endl;
}

void Game::ProcessMouseMovement(int x, int y)
{
    cout << "[GAME] Movement:" << x << ", " << y << endl;
}