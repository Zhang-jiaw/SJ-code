
#pragma once

#include "17-b2-date.h"
#include "17-b2-time.h"

class DateTime : public Date, public Time {
public:
	DateTime();
	DateTime(int y, int m, int d, int h, int mi, int s);
	DateTime(long long n);

	void set(int y = 1900, int m = 1, int d = 1, int h = 0, int mi = 0, int s = 0);
	void get(int &y, int &m, int &d, int &h, int &mi, int &s) const;
	void show() const;

	operator long long() const;

	DateTime operator+(int n) const;
	DateTime operator+(long long n) const;
	friend DateTime operator+(int n, const DateTime &dt);
	friend DateTime operator+(long long n, const DateTime &dt);
	DateTime operator-(int n) const;
	DateTime operator-(long long n) const;
	long long operator-(const DateTime &other) const;

	DateTime &operator++();
	DateTime operator++(int);
	DateTime &operator--();
	DateTime operator--(int);

	friend ostream &operator<<(ostream &out, const DateTime &dt);
	friend istream &operator>>(istream &in, DateTime &dt);

	bool operator==(const DateTime &other) const;
	bool operator!=(const DateTime &other) const;
	bool operator<(const DateTime &other) const;
	bool operator<=(const DateTime &other) const;
	bool operator>(const DateTime &other) const;
	bool operator>=(const DateTime &other) const;
};