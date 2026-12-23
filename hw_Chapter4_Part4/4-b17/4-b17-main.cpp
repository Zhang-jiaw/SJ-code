#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
double a, b, c;
const double EPS = 1e-6;
void fc(); 
void fc2(); 
void fc1(); 
void fc0(); 
int main() {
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
            fc2();
        }
        else if (delta == 0) {
            fc1();
        }
        else {
            fc0();
        }
    }
    return 0;
}