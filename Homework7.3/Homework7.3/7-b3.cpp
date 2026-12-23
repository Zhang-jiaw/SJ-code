#include <iostream>
using namespace std;
class Days 
{
private:
    int year;
    int month;
    int day;
    bool isLeapYear() const 
    {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }
    int getMonthDays(int m) const 
    {
        switch (m) 
        {
        case 1: return 31;
        case 2: return isLeapYear() ? 29 : 28;
        case 3: return 31;
        case 4: return 30;
        case 5: return 31;
        case 6: return 30;
        case 7: return 31;
        case 8: return 31;
        case 9: return 30;
        case 10: return 31;
        case 11: return 30;
        case 12: return 31;
        default: return 0;
        }
    }
public:
    Days(int y, int m, int d) : year(y), month(m), day(d) {}
    int calc_days();  
};
int Days::calc_days() 
{
    if (month < 1 || month > 12) 
    {
        return -1;
    }
    int maxDay = getMonthDays(month);
    if (day < 1 || day > maxDay) 
    {
        return -1;
    }
    int total = 0;
    for (int i = 1; i < month; ++i) 
    {
        total += getMonthDays(i);
    }
    total += day;

    return total;
}
int main()
{
    if (1) 
    {
        Days d1(2024, 3, 18);
        cout << "应该输出78， 实际是：" << d1.calc_days() << endl;
    }

    if (1)
    {
        Days d1(2026, 3, 18);
        cout << "应该输出77， 实际是：" << d1.calc_days() << endl;
    }

    if (1) 
    {
        Days d1(2024, 12, 31);
        cout << "应该输出366，实际是：" << d1.calc_days() << endl;
    }

    if (1)
    {
        Days d1(2026, 12, 31);
        cout << "应该输出365，实际是：" << d1.calc_days() << endl;
    }

    if (1) 
    {
        Days d1(2024, 2, 29);
        cout << "应该输出60， 实际是：" << d1.calc_days() << endl;
    }

    if (1) {
        Days d1(2026, 2, 29);
        cout << "应该输出-1， 实际是：" << d1.calc_days() << endl;
    }
    return 0;
}