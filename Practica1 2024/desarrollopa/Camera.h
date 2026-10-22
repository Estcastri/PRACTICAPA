#pragma once
#include "Solid.h"

class Camera : public Solid
{
public:
    Camera() {}

    void Render() override;
    void Update() override {}
    Solid* Clone() const override { return new Camera(*this); }
};
