#include "4-b16.h"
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