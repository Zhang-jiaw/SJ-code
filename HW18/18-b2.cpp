
#include <iostream>
#include <cmath>
#include "18-b2.h"
#undef integral
using namespace std;

::integral::integral() : lower(0), upper(0), n(0)
{
}

::integral::~integral()
{
}

double ::integral::integrate() const
{
    if (n < 2 || lower > upper)
        return 0;
    double h = (upper - lower) / n;
    double sum = 0;
    for (int i = 1; i <= n; i++)
        sum += f(lower + i * h);
    double result = sum * h;
    if (result == 0)
        return 0;
    return result;
}

istream& operator>>(istream& in, ::integral& item)
{
    while (true) {
        cout << "请输入" << item.title() << "的下限、上限及区间划分数量" << endl;
        in >> item.lower >> item.upper >> item.n;
        if (!in) {
            if (in.eof())
                return in;
            in.clear();
            in.ignore(10000, '\n');
            cout << "数据输入错误，请重新输入" << endl;
            continue;
        }
        if (item.lower > item.upper || item.n < 2) {
            cout << "数据输入错误，请重新输入" << endl;
            continue;
        }
        break;
    }
    cout << item.title() << "[" << item.lower << "~" << item.upper
         << "/n=" << item.n << "] : " << item.value() << endl;
    return in;
}

integral_sin::integral_sin() : ::integral()
{
}

const char* integral_sin::title() const
{
    return "sinxdx";
}

double integral_sin::f(double x) const
{
    return sin(x);
}

double integral_sin::value() const
{
    return integrate();
}

integral_cos::integral_cos() : ::integral()
{
}

const char* integral_cos::title() const
{
    return "cosxdx";
}

double integral_cos::f(double x) const
{
    return cos(x);
}

double integral_cos::value() const
{
    return integrate();
}

integral_exp::integral_exp() : ::integral()
{
}

const char* integral_exp::title() const
{
    return "e^xdx";
}

double integral_exp::f(double x) const
{
    return exp(x);
}

double integral_exp::value() const
{
    return integrate();
}
