#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#ifndef PRACTICASCLASE_VECTOR3D_H
#define PRACTICASCLASE_VECTOR3D_H



template <class S> class Vector3Dx;

typedef Vector3Dx<float> Vector3D;
typedef Vector3Dx<double> Vector3Dd;
typedef Vector3Dx<int> Vector3Di;


template<class S> class Vector3Dx
{
private:

    S x;
    S y;
    S z;

public:

    Vector3Dx(S xArgument = 0, S yArgument = 0, S zArgument = 0) : x(xArgument), y(yArgument), z(zArgument) {}

    inline S GetX() { return this->x; }
    inline S GetY() { return this->y; }
    inline S GetZ() { return this->z; }

    inline void SetX(const S& xToSet) { this->x = xToSet; }
    inline void SetY(const S& yToSet) { this->y = yToSet; }
    inline void SetZ(const S& zToSet) { this->z = zToSet; }

    Vector3Dx<S> operator+(Vector3Dx<S> other)
    {
        return Vector3Dx<S>(
            this->GetX() + other.GetX(),
            this->GetY() + other.GetY(),
            this->GetZ() + other.GetZ());
    }

    Vector3Dx<S> operator-(Vector3Dx<S> other);
    Vector3Dx<S> operator*(S value);
    Vector3Dx<S> operator/(S value);
    S operator*(Vector3Dx<S> other);

};

template <class S> Vector3Dx<S> Vector3Dx<S>::operator-(Vector3Dx<S> other)
{
    return Vector3Dx<S>(
        this->GetX() - other.GetX(),
        this->GetY() - other.GetY(),
        this->GetZ() - other.GetZ());
}

template <class S> Vector3Dx<S> Vector3Dx<S>::operator*(S value)
{
    return Vector3Dx<S>(
        this->GetX() * value,
        this->GetY() * value,
        this->GetZ() * value);
}

template <class S> Vector3Dx<S> Vector3Dx<S>::operator/(S value)
{
    return Vector3Dx<S>(
        this->GetX() / value,
        this->GetY() / value,
        this->GetZ() / value);
}

template <class S> S Vector3Dx<S>::operator*(Vector3Dx<S> other)
{
    return (this->GetX() * other.GetX() +
        this->GetY() * other.GetY() +
        this->GetZ() * other.GetZ()
        );
}


#endif //PRACTICASCLASE_VECTOR3D_H
