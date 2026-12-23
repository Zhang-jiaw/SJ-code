
#include <iostream>
#include <cmath>
#include "18-b1.h"
using namespace std;

Circle::Circle(double r) : radius(r)
{
}

void Circle::ShapeName()
{
    cout << "Circle" << endl;
}

double Circle::area()
{
    if (radius <= 0)
        return 0;
    return 3.14159 * radius * radius;
}

Square::Square(double s) : side(s)
{
}

void Square::ShapeName()
{
    cout << "Square" << endl;
}

double Square::area()
{
    if (side <= 0)
        return 0;
    return side * side;
}

Rectangle::Rectangle(double l, double w) : length(l), width(w)
{
}

void Rectangle::ShapeName()
{
    cout << "Rectangle" << endl;
}

double Rectangle::area()
{
    if (length <= 0 || width <= 0)
        return 0;
    return length * width;
}

Trapezoid::Trapezoid(double u, double l, double h)
    : upperBase(u), lowerBase(l), height(h)
{
}

void Trapezoid::ShapeName()
{
    cout << "Trapezoid" << endl;
}

double Trapezoid::area()
{
    if (upperBase <= 0 || lowerBase <= 0 || height <= 0)
        return 0;
    return (upperBase + lowerBase) * height / 2;
}

Triangle::Triangle(double x, double y, double z) : a(x), b(y), c(z)
{
}

void Triangle::ShapeName()
{
    cout << "Triangle" << endl;
}

double Triangle::area()
{
    if (a <= 0 || b <= 0 || c <= 0)
        return 0;
    if (a + b <= c || a + c <= b || b + c <= a)
        return 0;
    double p = (a + b + c) / 2;
    double s = p * (p - a) * (p - b) * (p - c);
    if (s <= 0)
        return 0;
    return sqrt(s);
}
