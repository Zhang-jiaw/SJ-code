#include <iostream>
#include <iomanip> 
using namespace std;
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
int getDaysInMonth(int year, int month)
{
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeapYear(year)) 
    {
        return 29;
    }
    return days[month - 1];
}
int getFirstDayOfYear(int year) 
{
    int totalDays = 0;
    for (int i = 1900; i < year; i++)
    {
        totalDays += isLeapYear(i) ? 366 : 365;
    }
    return (totalDays + 1) % 7;
}
void printMonthHeader(int month) 
{
    const char* monthNames[] = { "1月", "2月", "3月", "4月", "5月", "6月", "7月", "8月", "9月", "10月", "11月", "12月" };
    cout << setw(14) << "" << setw(4) << left << monthNames[month - 1] << setw(14) << "";
    cout << setw(4) << ""; 
}
void printWeekHeader()
{
    cout << left; 
    cout << setw(4) << "Sun" << setw(4) << "Mon" << setw(4) << "Tue"
        << setw(4) << "Wed" << setw(4) << "Thu" << setw(4) << "Fri"
        << setw(4) << "Sat";
    cout << setw(4) << ""; 
}
void printDateLine(int line, int startDay, int daysInMonth) 
{
    for (int i = 0; i < 7; i++)
    {
        int pos = line * 7 + i;
        if (pos < startDay || (pos - startDay + 1) > daysInMonth)
        {
            cout << setw(4) << ""; 
        }
        else {
            cout << setw(4) << (pos - startDay + 1);
        }
    }
    cout << setw(4) << ""; 
}
int main() 
{
    const int MONTHS_PER_LINE = 3; 
    int year;
    cout << "请输入年份(1900-2100): ";
    cin >> year;
    if (year < 1900 || year > 2100) 
    {
        cout << "年份超出范围！" << endl;
        return 0;
    }
    int firstDay = getFirstDayOfYear(year);
    cout << endl << year << "年的日历:" << endl << endl;
    for (int group = 0; group < 12; group += MONTHS_PER_LINE)
    {
        for (int i = 0; i < MONTHS_PER_LINE; i++) 
        {
            int month = group + i + 1;
            if (month > 12) break;
            printMonthHeader(month);
        }
        cout << endl;
        for (int i = 0; i < MONTHS_PER_LINE; i++)
        {
            printWeekHeader();
        }
        cout << endl;
        for (int line = 0; line < 6; line++)
        {
            for (int i = 0; i < MONTHS_PER_LINE; i++)
            {
                int month = group + i + 1;
                if (month > 12) break;
                int days = getDaysInMonth(year, month);
                printDateLine(line, firstDay, days);
                if (i == MONTHS_PER_LINE - 1)
                {
                    firstDay = (firstDay + days) % 7;
                }
            }
            cout << endl;
        }
        cout << endl; 
    }
    return 0;
}