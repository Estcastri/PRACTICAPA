#pragma once
#include "Solid.h"

class EmmiterConfiguration {
private:
    int numberOfParticles;  // Número máximo de partículas que emitirá el emisor.
    int emissionPeriod;     // Intervalo de tiempo entre la creación de partículas (en milisegundos).
    Solid* particleTemplate; // Puntero a la partícula de referencia (puede ser cualquier derivado de Solid).

public:
    // Constructor que acepta los tres argumentos.
    EmmiterConfiguration(int numParticles, int period, Solid* particle)
        : numberOfParticles(numParticles), emissionPeriod(period), particleTemplate(particle) {}

    // Métodos de acceso (getters y setters).
    int GetNumberOfParticles() const { return numberOfParticles; }
    void SetNumberOfParticles(int numParticles) { numberOfParticles = numParticles; }

    int GetEmissionPeriod() const { return emissionPeriod; }
    void SetEmissionPeriod(int period) { emissionPeriod = period; }

    Solid* GetParticleTemplate() const { return particleTemplate; }
    void SetParticleTemplate(Solid* particle) { particleTemplate = particle; }
};

