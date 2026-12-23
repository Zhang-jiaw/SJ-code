#include "7-b6.h"
#include <iostream>
using namespace std;
bool Date::isLeap(int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
int Date::getDaysOfMonth(int y, int m) const {
    switch (m) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return isLeap(y) ? 29 : 28;
    default:
        return 0; 
    }
}
void Date::daysToDate(int days) {
    if (days < 1) days = 1;
    int maxDays = 0;
    for (int y = 1900; y <= 2099; ++y) {
        maxDays += isLeap(y) ? 366 : 365;
    }
    if (days > maxDays) days = maxDays;
    year = 1900;
    month = 1;
    day = 1;
    while (days > (isLeap(year) ? 366 : 365)) {
        days -= isLeap(year) ? 366 : 365;
        year++;
    }
    while (days > getDaysOfMonth(year, month)) {
        days -= getDaysOfMonth(year, month);
        month++;
    }
    day = days;
}
void Date::checkAndFixDate(int& y, int& m, int& d) {
    if (y < 1900 || y > 2099) {
        y = 2000;
    }
    if (m < 1 || m > 12) {
        m = 1;
    }
    int maxDay = getDaysOfMonth(y, m);
    if (d < 1 || d > maxDay) {
        d = 1;
    }
}
Date::Date() : year(2000), month(1), day(1) {}
Date::Date(int y, int m, int d) {
    int tempY = y;
    int tempM = m;
    int tempD = d;
    checkAndFixDate(tempY, tempM, tempD);
    year = tempY;
    month = tempM;
    day = tempD;
}
Date::Date(int days) {
    daysToDate(days);
}
void Date::set(int y, int m, int d) {
    int tempY = (y == 0) ? this->year : y;
    int tempM = (m == 0) ? this->month : m;
    int tempD = (d == 0) ? this->day : d;
    checkAndFixDate(tempY, tempM, tempD);
    this->year = tempY;
    this->month = tempM;
    this->day = tempD;
}
void Date::set(int y, int m) {
    set(y, m, 1);
}
void Date::set(int y) {
    set(y, 1, 1);
}
void Date::get(int& y, int& m, int& d) const {
    y = year;
    m = month;
    d = day;
}
void Date::show() const {
    cout << year << "." << month << "." << day << endl;
}