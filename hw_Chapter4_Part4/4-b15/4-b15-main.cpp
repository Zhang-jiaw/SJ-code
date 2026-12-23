#include <iostream>
#include <cmath>
#include <iomanip>
#include "4-b15-sub.cpp"
int main() {
    double a, b, c;
    cout << "请输入一元二次方程的系数 a, b, c：\n";
    cin >> a >> b >> c;
    if (fabs(a) < EPS) a = 0;
    if (fabs(b) < EPS) b = 0;
    if (fabs(c) < EPS) c = 0;
    if (a == 0) {
        fc();
    }
    else {
        double delta = b * b - 4 * a * c;
        if (fabs(delta) < EPS) delta = 0;
        if (delta > 0) {
            fc2(a, b, delta);
        }
        else if (delta == 0) {
            fc1(a, b);
        }
        else {
            fc0(a, b, delta);
        }
    }
    return 0;
}