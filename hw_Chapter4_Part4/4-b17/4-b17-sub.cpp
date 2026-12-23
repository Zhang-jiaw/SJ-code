#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
extern double a, b, c;
extern const double EPS;
void fc() {
    cout << "不是一元二次方程" << endl;
}
void fc2() {
    double delta = b * b - 4 * a * c;
    double sqrtDelta = sqrt(delta);
    double x1 = (-b + sqrtDelta) / (2 * a);
    double x2 = (-b - sqrtDelta) / (2 * a);
    if (fabs(x1) < EPS) x1 = 0;
    if (fabs(x2) < EPS) x2 = 0;
    if (x1 < x2) swap(x1, x2); 
    cout << "有两个不等实根：\n" << endl;
    cout << "x1=" << fixed << setprecision(6) << x1 << endl;
    cout << "x2=" << fixed << setprecision(6) << x2 << endl;
}
void fc1() {
    double x = -b / (2 * a);
    if (fabs(x) < EPS) x = 0;

    cout << "有两个相等实根：\n" << endl;
    cout << "x1=x2=" << fixed << setprecision(6) << x << endl;
}
void fc0() {
    double delta = b * b - 4 * a * c;
    double real = -b / (2 * a);
    double imag = sqrt(-delta) / (2 * a);
    if (fabs(real) < EPS) real = 0;
    if (fabs(imag) < EPS) imag = 0;
    cout << "有两个虚根：\n" << endl;
    if (fabs(fabs(imag) - 1.0) < EPS) {
        if (fabs(real) < EPS) {
            cout << "x1=i" << endl;
            cout << "x2=-i" << endl;
        }
        else {
            cout << "x1=" << fixed << setprecision(6) << real << "+i" << endl;
            cout << "x2=" << fixed << setprecision(6) << real << "-i" << endl;
        }
    }
    else {
        if (fabs(real) < EPS) {
            cout << "x1=" << fixed << setprecision(6) << imag << "i" << endl;
            cout << "x2=" << fixed << setprecision(6) << -imag << "i" << endl;
        }
        else {
            cout << "x1=" << fixed << setprecision(6) << real << "+"
                << fixed << setprecision(6) << imag << "i" << endl;
            cout << "x2=" << fixed << setprecision(6) << real << "-"
                << fixed << setprecision(6) << imag << "i" << endl;
        }
    }
}