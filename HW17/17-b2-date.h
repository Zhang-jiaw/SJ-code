
#pragma once

#include <iostream>
using namespace std;

class Date {
protected:
	int year;
	int month;
	int day;

	void set_by_index(long long n);

public:
	Date();
	Date(int y, int m, int d);
	Date(int n);

	void set(int y, int m = 1, int d = 1);
	void get(int &y, int &m, int &d) const;
	void show() const;

	operator int() const;

	Date operator+(int n) const;
	friend Date operator+(int n, const Date &d);
	Date operator-(int n) const;
	int operator-(const Date &other) const;

	Date &operator++();
	Date operator++(int);
	Date &operator--();
	Date operator--(int);

	friend ostream &operator<<(ostream &out, const Date &d);
	friend istream &operator>>(istream &in, Date &d);

	bool operator==(const Date &other) const;
	bool operator!=(const Date &other) const;
	bool operator<(const Date &other) const;
	bool operator<=(const Date &other) const;
	bool operator>(const Date &other) const;
	bool operator>=(const Date &other) const;
};
