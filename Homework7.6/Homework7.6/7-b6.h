#pragma once
#include <iostream>
using namespace std;
class Date {
private:
    int year;
    int month;
    int day;
    bool isLeap(int y) const;
    int getDaysOfMonth(int y, int m) const;
    void daysToDate(int days);
    void checkAndFixDate(int& y, int& m, int& d);
public:
    Date();
    Date(int y, int m, int d);
    Date(int days);
    void set(int y, int m, int d);
    void set(int y, int m);
    void set(int y);
    void get(int& y, int& m, int& d) const;
    void show() const;
};