#include <iostream>
#include <iomanip>
using namespace std;
int testmain()
{
    int a;
    cout<< "请输入一个[1,30000)的整数:\n" <<endl;
    cin >> a ;
    cout << "万位 "<<": " << (a / 10000) << endl;
    cout << "千位 " << ": " << (a % 10000 / 1000) << endl;
    cout << "百位 " << ": " << (a % 1000 / 100) << endl;
    cout << "十位 " << ": " << (a % 100 /10) << endl;
    cout << "个位 " << ": " << (a % 10) << endl;
    return 0;
}