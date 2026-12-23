#pragma once
#include <cmath>
class point {
private:
    int x;
    int y;
public:
    point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    int getx() const
    {
        return x;
    }
    int gety() const
    {
        return y;
    }
    void set(int x_, int y_)
    {
        x = x_;
        y = y_;
    }
};
class triangle {
private:
    point p1;
    point p2;
    point p3;
public:
    triangle(int p1_x, int p1_y, int p2_x, int p2_y, int p3_x, int p3_y)
    {
        p1.set(p1_x, p1_y);
        p2.set(p2_x, p2_y);
        p3.set(p3_x, p3_y);
    }
    double area()
    {
        int x1 = p1.getx(), y1 = p1.gety();
        int x2 = p2.getx(), y2 = p2.gety();
        int x3 = p3.getx(), y3 = p3.gety();
        int cross = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);

        if (cross == 0)
            return -1;
        else
            return std::abs(cross) / 2.0;
    }
};