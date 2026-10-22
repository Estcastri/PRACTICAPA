#pragma once
#include <chrono>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Solid.h"
#include "Cube.h"
#include "Sphere.h"

using namespace std::chrono;

class Emitter {
private:
    milliseconds initialMilliseconds;
    long lastUpdateTime;
    std::vector<Solid*> particles;
    std::vector<Solid*> prototypes; // Lista de prototipos de partículas
    int emissionInterval; // Intervalo de emisión en milisegundos
    int maxParticles; // Número máximo de partículas a generar
    int particlesEmitted; // Contador de partículas emitidas

public:
    Emitter(std::vector<Solid*> prototypes, int emissionInterval, int maxParticles)
        : prototypes(prototypes), emissionInterval(emissionInterval), maxParticles(maxParticles), particlesEmitted(0) {
        this->initialMilliseconds = duration_cast<milliseconds>(system_clock::now().time_since_epoch());
        this->lastUpdateTime = 0;
        srand(static_cast<unsigned int>(std::time(nullptr))); // Inicializar la semilla para números aleatorios
    }

    void Update() {
        if (particlesEmitted >= maxParticles) return; // Detener la emisión si se ha alcanzado el máximo

        milliseconds currentTime = duration_cast<milliseconds>(system_clock::now().time_since_epoch());
        if ((currentTime.count() - this->initialMilliseconds.count()) - this->lastUpdateTime > this->emissionInterval) {
            // Seleccionar un prototipo aleatoriamente
            int prototypeIndex = rand() % prototypes.size();
            Solid* prototype = prototypes[prototypeIndex];

            // Generar nueva partícula
            Solid* newParticle = prototype->Clone();
            // Modificar propiedades de la nueva partícula
            ModifyParticle(newParticle);
            // Añadir la nueva partícula al vector de partículas
            this->particles.push_back(newParticle);
            // Actualizar el tiempo de la última emisión
            this->lastUpdateTime = currentTime.count() - this->initialMilliseconds.count();
            // Incrementar el contador de partículas emitidas
            particlesEmitted++;
        }
    }

    void ModifyParticle(Solid* particle) {
        // Modificar las propiedades de la partícula (posición, color, etc.)
        // Cambiar la posición aleatoriamente dentro del rango de la pantalla
        float randomX = static_cast<float>(rand()) / RAND_MAX * 10 - 5; // Rango [-5, 5]
        float randomY = static_cast<float>(rand()) / RAND_MAX * 10 - 5; // Rango [-5, 5]
        float randomZ = static_cast<float>(rand()) / RAND_MAX * -5 - 2; // Rango [-7, -2]
        particle->SetPosition(Vector3D(randomX, randomY, randomZ));

        // Cambiar el color aleatoriamente, evitando el color de fondo
        const float backgroundRed = 0.6f;
        const float backgroundGreen = 0.8f;
        const float backgroundBlue = 0.7f;

        float randomRed, randomGreen, randomBlue;
        do {
            randomRed = static_cast<float>(rand()) / RAND_MAX;
            randomGreen = static_cast<float>(rand()) / RAND_MAX;
            randomBlue = static_cast<float>(rand()) / RAND_MAX;
        } while (randomRed == backgroundRed && randomGreen == backgroundGreen && randomBlue == backgroundBlue);

        float randomAlpha = 1.0f; // Opacidad máxima
        particle->SetColor(Color(randomRed, randomGreen, randomBlue, randomAlpha));
    }

    const std::vector<Solid*>& GetParticles() const {
        return particles;
    }
};