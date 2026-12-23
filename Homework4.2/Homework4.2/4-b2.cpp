#include <iostream>
#include <cstdio>
using namespace std;
int zeller(int y, int m, int d) {
    if (m == 1 || m == 2) {
        m += 12;
        y--;
    }
    int c = y / 100;      
    int yy = y % 100;    
    int w = yy + yy / 4 + c / 4 - 2 * c + 13 * (m + 1) / 5 + d - 1;
    w = (w % 7 + 7) % 7; 
    switch (w) {
        case 0:
            cout << "星期日";
            break;
        case 1:
            cout << "星期一";
            break;
        case 2:
            cout << "星期二";
            break;
        case 3:
            cout << "星期三";
            break;
        case 4:
            cout << "星期四";
            break;
        case 5:
            cout << "星期五";
            break;
        case 6:
            cout << "星期六";
            break;
    return w;
    }
}
int main() {
    int year, month, day;
    while (true) {
        cout << "请输入年[1900, 2100]、月、日:\n";
        cin >> year >> month >> day;
        if (year <= 1900 || year >= 2100) {
            cout << "年份不正确，请重新输入\n";
            continue;
        }
        if (month < 1 || month > 12) {
            cout << "月份不正确，请重新输入\n";
            continue;
        }
        bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        int max_day;
        switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            max_day = 31;
            break;
        case 4: case 6: case 9: case 11:
            max_day = 30;
            break;
        case 2:
            max_day = is_leap ? 29 : 28;
            break;
        }
        if (day < 1 || day > max_day) {
            cout << "日期不正确，请重新输入\n";
            continue;
        }
        break;
    }
    zeller(year, month, day);
    return 0;
}

