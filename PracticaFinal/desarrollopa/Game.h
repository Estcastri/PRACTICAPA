#include "Cube.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_GAME_H
#define PRACTICASCLASE_GAME_H
#include "Teapot.h"
#include "Cube.h"
#include "Sphere.h"
#include "Display.h"
#include "Torus.h"
#include "Cylinder.h"
#include "Scene.h"
#include "Triangle.h"
#include "ModelLoader.h"

using namespace std;

class Game
{
private:

    Scene mainScene;

public:

    Game() {}

    void Init();
    void Render();
    void Update();
    void ProcessKeyPressed(unsigned char key, int px, int py);
    void ProcessMouseMovement(int x, int y);
    void ProcessMouseClicked(int button, int state, int x, int y);
};


#endif //PRACTICASCLASE_GAME_H
