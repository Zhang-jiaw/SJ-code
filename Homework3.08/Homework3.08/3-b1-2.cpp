#include <iostream>
#include <iomanip>
using namespace std;
const double Pi = 3.14159;
int main() 
{
    double r, h;
    cout << "请输入半径和高度" << endl;
    cin >> r >> h;  
    cout << fixed << setprecision(2);
    cout << left << setw(12) << "圆周长" << " : " << (2 * Pi * r) << endl;
    cout << left << setw(12) << "圆面积" << " : " << (Pi * r * r) << endl;
    cout << left << setw(12) << "圆球表面积" << " : " << (4 * Pi * r * r) << endl;
    cout << left << setw(12) << "圆球体积" << " : " << (4.0 / 3.0 * Pi * r * r * r) << endl;
    cout << left << setw(12) << "圆柱体积" << " : " << (Pi * r * r * h) << endl;
    return 0;
}