#include <iostream>
using namespace std;
int main() {
    cout << "请输入年，月，日" << endl;
    int year, month, day;
    cin >> year >> month >> day;
    if (month < 1 || month > 12) 
    {
        cout << "输入错误-月份不正确" << endl;
        return 0;
    }
    bool run = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int max;
    switch (month) 
    {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        max = 31;
        break;
    case 4: case 6: case 9: case 11:
        max = 30;
        break;
    case 2:
        max = run ? 29 : 28;
        break;
    default:
        max = 0;
        break;
    }
    if (day < 1 || day > max) 
    { 
        cout << "输入错误-日与月的关系非法" << endl;
        return 0;
    }
    int total = day;
    if (month > 1) total += 31;    
    if (month > 2) total += run ? 29 : 28; 
    if (month > 3) total += 31;    
    if (month > 4) total += 30;    
    if (month > 5) total += 31;    
    if (month > 6) total += 30;   
    if (month > 7) total += 31;    
    if (month > 8) total += 31;    
    if (month > 9) total += 30;    
    if (month > 10) total += 31;   
    if (month > 11) total += 30;   
    cout << year << "-" << month << "-" << day << "是" << year << "年的第" << total << "天" << endl;
    return 0;
}