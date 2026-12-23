#include "4-b16.h"
void fc1(double a, double b) {
    double x = -b / (2 * a);
    if (fabs(x) < EPS) x = 0;
    cout << "有两个相等实根：\n"
        << fixed << setprecision(6) << x << endl;
}