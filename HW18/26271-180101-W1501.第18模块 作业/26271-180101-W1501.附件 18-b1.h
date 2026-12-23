#pragma once

class Shape {
protected:
    //根据需要加入相应的成员，也可以为空
public:
    virtual void ShapeName() = 0; //此句不准动
    //根据需要加入相应的成员，也可以为空
    virtual double area() { return 0; };
};

//此处给出五个类的定义(成员函数采用体外实现形式)
