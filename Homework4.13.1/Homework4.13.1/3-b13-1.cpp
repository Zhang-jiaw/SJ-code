#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;
int main() {
    int year, month, week;
    bool ny = false;
    while (!ny) {
        cout << "请输入年份(2000-2030)和月份(1-12)：";
        if (cin >> year >> month) {
            if (year >= 2000 && year <= 2030 && month >= 1 && month <= 12) {
                ny = true;
            }
            else {
                cout << "输入非法,请重新输入\n" << endl;
            }
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入非法,请重新输入\n" << endl;
        }
    }
    ny = false;
    while (!ny) {
        cout << "请输入" << year << "年" << month << "月1日的星期(0-6表示星期日-星期六)：";
        if (cin >> week && week >= 0 && week <= 6) {
            ny = true;
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入非法,请重新输入\n" << endl;
        }
    }
    int days;
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
        days = 31;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11) {
        days = 30;
    }
    else { 
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            days = 29;
        }
        else {
            days = 28;
        }
    }
    cout << "\n" << year << "年" << month << "月的月历为：\n" << endl;
    cout << "星期日  星期一  星期二  星期三  星期四  星期五  星期六" << endl;
    for (int i = 0; i < week; i++) {
        cout << setw(8) << " ";
    }
    int p = week; 
    for (int day = 1; day <= days; day++) {
        cout << setw(8) << left << day; 
        p++;
        if (p % 7 == 0) {
            cout << endl;
        }
    }
    if (p % 7 != 0) {
        cout << endl;
    }
    return 0;
}
