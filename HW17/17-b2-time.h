
#pragma once

#include <iostream>
using namespace std;

class Time {
protected:
	int hour;
	int minute;
	int second;

	void set_by_index(long long n);

public:
	Time();
	Time(int h, int m, int s);
	Time(int n);

	void set(int h, int m = 0, int s = 0);
	void get(int &h, int &m, int &s) const;
	void show() const;

	operator int() const;

	Time operator+(int n) const;
	friend Time operator+(int n, const Time &t);
	Time operator-(int n) const;
	int operator-(const Time &other) const;

	Time &operator++();
	Time operator++(int);
	Time &operator--();
	Time operator--(int);

	friend ostream &operator<<(ostream &out, const Time &t);
	friend istream &operator>>(istream &in, Time &t);

	bool operator==(const Time &other) const;
	bool operator!=(const Time &other) const;
	bool operator<(const Time &other) const;
	bool operator<=(const Time &other) const;
	bool operator>(const Time &other) const;
	bool operator>=(const Time &other) const;
};
