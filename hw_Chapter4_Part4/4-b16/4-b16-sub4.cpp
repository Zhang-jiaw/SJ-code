#include "4-b16.h"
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