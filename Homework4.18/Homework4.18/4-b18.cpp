#include <iostream>
using namespace std;
int max(int a, int b) {
    return a > b ? a : b;
}
int max(int a, int b, int c) {
    int temp = max(a, b);
    return max(temp, c);
}
int max(int a, int b, int c, int d) {
    int temp = max(a, b, c);
    return max(temp, d);
}
int main() {
    int num;
    bool flag;
    do {
        flag = true;
        cout << "请输入个数num及num个正整数：" << endl;
        if (!(cin >> num)) {
            cin.clear();
            while (cin.get() != '\n');
            continue;
        }
        if (num < 2 || num > 4) {
            cout << "个数输入错误" << endl;
            return 0;
        }
        int a, b, c, d;
        if (num == 2) {
            if (!(cin >> a >> b)) {
                cin.clear();
                while (cin.get() != '\n');
                flag = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << endl;
            cout << "max=" << max(a, b) << endl;
        }
        else if (num == 3) {
            if (!(cin >> a >> b >> c)) {
                cin.clear();
                while (cin.get() != '\n');
                flag = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << " " << c << endl;
            cout << "max=" << max(a, b, c) << endl;
        }
        else if (num == 4) {
            if (!(cin >> a >> b >> c >> d)) {
                cin.clear();
                while (cin.get() != '\n');
                flag = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << " " << c << " " << d << endl;
            cout << "max=" << max(a, b, c, d) << endl;
        }
    } while (!flag);
    return 0;
}