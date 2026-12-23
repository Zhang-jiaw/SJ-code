#include <iostream>
using namespace std;
int min(int a, int b) {
    return a < b ? a : b;
}
int min(int a, int b, int c) {
    int temp = min(a, b);
    return min(temp, c);
}
int min(int a, int b, int c, int d) {
    int temp = min(a, b, c);
    return min(temp, d);
}
int main() {
    int num;
    bool input;
    do {
        input = true;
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
                input = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << endl;
            cout << "min=" << min(a, b) << endl;
        }
        else if (num == 3) {
            if (!(cin >> a >> b >> c)) {
                cin.clear();
                while (cin.get() != '\n');
                input = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << " " << c << endl;
            cout << "min=" << min(a, b, c) << endl;
        }
        else if (num == 4) {
            if (!(cin >> a >> b >> c >> d)) {
                cin.clear();
                while (cin.get() != '\n');
                input = false;
                continue;
            }
            while (cin.get() != '\n');
            cout << num << " " << a << " " << b << " " << c << " " << d << endl;
            cout << "min=" << min(a, b, c, d) << endl;
        }
    } while (!input);
    return 0;
}