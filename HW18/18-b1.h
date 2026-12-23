
#pragma once

class Shape {
protected:
    //根据需要加入相应的成员，也可以为空
public:
    virtual void ShapeName() = 0; //此句不准动
    //根据需要加入相应的成员，也可以为空
    virtual double area() { return 0; };
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r);
    void ShapeName();
    double area();
};

class Square : public Shape {
private:
    double side;
public:
    Square(double s);
    void ShapeName();
    double area();
};

class Rectangle : public Shape {
private:
    double length;
    double width;
public:
    Rectangle(double l, double w);
    void ShapeName();
    double area();
};

class Trapezoid : public Shape {
private:
    double upperBase;
    double lowerBase;
    double height;
public:
    Trapezoid(double u, double l, double h);
    void ShapeName();
    double area();
};

class Triangle : public Shape {
private:
    double a;
    double b;
    double c;
public:
    Triangle(double x, double y, double z);
    void ShapeName();
    double area();
};
