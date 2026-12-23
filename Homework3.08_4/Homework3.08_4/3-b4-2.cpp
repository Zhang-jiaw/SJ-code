#include <iostream>
#include <iomanip>   
#include <cmath>    
using namespace std;
const double Pi = 3.14159;
int testmain() 
{
    cout << "请输入三角形的两边及其夹角(角度)" << endl;
    int a, b, c;
    cin >> a >> b >> c;
    float d = static_cast<float>(c) * static_cast<float>(Pi) / 180.0f;
    float s = 0.5f * static_cast<float>(a) * static_cast<float>(b) * sinf(d);
    cout << "三角形面积为 : " << fixed << setprecision(3) << s << endl;
    return 0;
}