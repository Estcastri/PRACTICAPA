#include "Game.h"
#include <iostream>

void Game::Init()
{
    cout << "[GAME] Init..." << endl;

    // Inicializar el emisor de partículas
    Cube* prototypeCube = new Cube();
    Sphere* prototypeSphere = new Sphere();
    std::vector<Solid*> prototypes = { prototypeCube, prototypeSphere };
    emitter = new Emitter(prototypes, 250, 200); // Intervalo de 0.25 segundos, máximo 200 partículas
}

void Game::Render()
{
    this->mainScene.Render();
    const std::vector<Solid*>& particles = emitter->GetParticles();
    for (Solid* particle : particles) {
        particle->Render();
    }
}

void Game::Update()
{
    this->mainScene.Update();
    emitter->Update();
}

void Game::ProcessKeyPressed(unsigned char key, int px, int py)
{
    //this->display1.ProcessKeyPressed(key, px, py);
}

void Game::ProcessMouseClicked(int button, int state, int x, int y)
{
    cout << "[GAME] Click:" << button << endl;
}

void Game::ProcessMouseMovement(int x, int y)
{
    cout << "[GAME] Movement:" << x << ", " << y << endl;
}