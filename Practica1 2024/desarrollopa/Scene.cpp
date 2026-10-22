#include "Scene.h"

void Scene::AddGameObject(Solid* gameObjectToAdd)
{
    this->gameObjects.push_back(gameObjectToAdd);
}

void Scene::Init()
{
}

void Scene::Render()
{
    this->camera.Render();
    for (Solid* gameObject : this->gameObjects)
    {
        gameObject->Render();
    }
}

void Scene::Update()
{
    for (Solid* gameObject : this->gameObjects)
    {
        gameObject->Update();
    }
}

void Scene::ProcessKeyPressed(unsigned char key, int px, int py) {}

void Scene::ProcessMouseMovement(int x, int y) {}

void Scene::ProcessMouseClicked(int button, int state, int x, int y) {}