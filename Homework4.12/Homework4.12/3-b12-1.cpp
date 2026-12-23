#include <iostream>
using namespace std;
int main()
{
    int x;
    while (1)
    {
        cout << "请输入x的值[0-100]：";
        if (cin >> x)
        {
            if (x >= 0 && x <= 100)
                break;
            else
            {
                while (getchar() != '\n');
                cout << "输入范围错误[x=" << x << "]，请输入0-100之间的整数！" << endl;
            }
        }
        else
        {
            cin.clear();
            while (getchar() != '\n');
            cout << "输入格式错误，请输入0-100之间的整数！" << endl;
        }
    }
    cout << "cin.fail()=" << cin.fail() << " x=" << x << endl;
    return 0;
}
