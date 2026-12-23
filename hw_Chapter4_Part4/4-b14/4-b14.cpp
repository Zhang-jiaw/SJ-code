#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
const double EPS = 1e-6;
void fc() {
    cout << "不是一元二次方程" << endl;
}
void fc2(double a, double b, double delta) {
    double sqrtDelta = sqrt(delta);
    double x1 = (-b + sqrtDelta) / (2 * a);
    double x2 = (-b - sqrtDelta) / (2 * a);
    if (fabs(x1) < EPS) x1 = 0;
    if (fabs(x2) < EPS) x2 = 0;
    if (x1 < x2) swap(x1, x2);
    cout << "有两个不等实根：\n"
        << fixed << setprecision(6) << x1 << " "
        << fixed << setprecision(6) << x2 << endl;
}
void fc1(double a, double b) {
    double x = -b / (2 * a);
    if (fabs(x) < EPS) x = 0;
    cout << "有两个相等实根：\n"
        << fixed << setprecision(6) << x << endl;
}
void fc0(double a, double b, double delta) {
    double real = -b / (2 * a);
    double imag = sqrt(-delta) / (2 * a);
    if (fabs(real) < EPS) real = 0;
    if (fabs(imag) < EPS) imag = 0;
    cout << "有两个虚根：\n";
    if (fabs(fabs(imag) - 1.0) < EPS) {
        if (fabs(real) < EPS) {
            cout << "+i, -i";
        }
        else {
            cout << fixed << setprecision(6) << real << "+i, "
                << fixed << setprecision(6) << real << "-i";
        }
    }
    else {
        if (fabs(real) < EPS) {
            cout << fixed << setprecision(6) << imag << "i, "
                << fixed << setprecision(6) << -imag << "i";
        }
        else {
            cout << fixed << setprecision(6) << real << "+"
                << fixed << setprecision(6) << imag << "i, "
                << fixed << setprecision(6) << real << "-"
                << fixed << setprecision(6) << imag << "i";
        }
    }
    cout << endl;
}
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