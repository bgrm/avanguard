#pragma once

struct Vector
{
    int y = 0;
    int x = 0;

    Vector& operator+= (const Vector& he);
    Vector& operator-= (const Vector& he);
    Vector operator+ (const Vector& he) const;
    Vector operator- (const Vector& he) const;
    Vector operator* (int p) const;
    Vector operator/ (int p) const;

    static Vector up();
    static Vector right();
    static Vector down();
    static Vector left();
};
