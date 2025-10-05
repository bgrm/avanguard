#include "vector.h"

Vector& Vector::operator+= (const Vector& he)
{
    y += he.y;
    x += he.x;
    return *this;
}

Vector& Vector::operator-= (const Vector& he)
{
    y -= he.y;
    x -= he.x;
    return *this;
}

Vector Vector::operator+ (const Vector& he) const
{
    Vector result(he);
    return result += *this;
}

Vector Vector::operator- (const Vector& he) const
{
    Vector result = he * (-1);
    return result += *this;
}

Vector Vector::operator* (int p) const
{
    return Vector { y * p, x * p };
}

Vector Vector::operator/ (int p) const
{
    return Vector { y / p, x / p };
}

Vector Vector::up()
{
    return Vector { -1, 0 };
}

Vector Vector::right()
{
    return Vector { 0, 1 };
}

Vector Vector::down()
{
    return Vector { 1, 0 };
}

Vector Vector::left()
{
    return Vector { 0, -1 };
}
