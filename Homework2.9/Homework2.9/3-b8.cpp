#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
int main() 
{
    double x;
    while (true) 
    {
        cout << "请输入x的值[-10 ~ +65]" << endl;
        cin >> x;
        if (x < -10 || x > 65) {
            cout << "输入非法，请重新输入" << endl;
            continue;
        }
        break;
    }
    double sum = 1.0;    
    double t = 1.0;   
    int n = 0;           
    while (true) 
    {
        n++;
        t *= x / n;
        if (fabs(t) < 1e-6) 
            break;      
        sum += t;
    }
    cout << "迭代终值 n=" << n << " |x^" << n << "/" << n << "!|="<< scientific << setprecision(10) << fabs(t) << endl;
    cout << "e^" << fixed << setprecision(0) << x << "="<< setprecision(10) << sum << endl;
    return 0;
}