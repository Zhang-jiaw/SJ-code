#include <iostream>
using namespace std;
int is_power(int num, int base)
{
    if (num == 1) {
        return true;
    }
    if (num < base || num % base != 0) {
        return false;
    }
    return is_power(num / base, base);
}
int main()
{
    int num, base;
    cout << "请输入整数num及基数base" << endl;
    cin >> num >> base;

    if (is_power(num, base)) {
        cout << num << "是" << base << "的幂" << endl;
    }
    else {
        cout << num << "不是" << base << "的幂" << endl;
    }
    return 0;
}