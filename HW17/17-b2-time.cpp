
#include <iostream>
#include <iomanip>
#include "17-b2-time.h"
using namespace std;

static const int TIME_CYCLE = 86400;

static bool valid_time(int h, int m, int s)
{
	return h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60;
}

static long long normalize_time(long long n)
{
	n %= TIME_CYCLE;
	if (n < 0)
		n += TIME_CYCLE;
	return n;
}

void Time::set_by_index(long long n)
{
	n = normalize_time(n);
	hour = (int)(n / 3600);
	minute = (int)(n % 3600 / 60);
	second = (int)(n % 60);
}

Time::Time()
	: hour(0), minute(0), second(0)
{
}

Time::Time(int h, int m, int s)
	: hour(0), minute(0), second(0)
{
	set(h, m, s);
}

Time::Time(int n)
	: hour(0), minute(0), second(0)
{
	set_by_index(n);
}

void Time::set(int h, int m, int s)
{
	if (!valid_time(h, m, s)) {
		hour = 0;
		minute = 0;
		second = 0;
		return;
	}
	hour = h;
	minute = m;
	second = s;
}

void Time::get(int &h, int &m, int &s) const
{
	h = hour;
	m = minute;
	s = second;
}

void Time::show() const
{
	cout << *this << endl;
}

Time::operator int() const
{
	return hour * 3600 + minute * 60 + second;
}

Time Time::operator+(int n) const
{
	Time result;
	result.set_by_index((long long)(int)(*this) + n);
	return result;
}

Time operator+(int n, const Time &t)
{
	return t + n;
}

Time Time::operator-(int n) const
{
	Time result;
	result.set_by_index((long long)(int)(*this) - n);
	return result;
}

int Time::operator-(const Time &other) const
{
	return (int)(*this) - (int)other;
}

Time &Time::operator++()
{
	set_by_index((long long)(int)(*this) + 1);
	return *this;
}

Time Time::operator++(int)
{
	Time old(*this);
	++*this;
	return old;
}

Time &Time::operator--()
{
	set_by_index((long long)(int)(*this) - 1);
	return *this;
}

Time Time::operator--(int)
{
	Time old(*this);
	--*this;
	return old;
}

ostream &operator<<(ostream &out, const Time &t)
{
	char old_fill = out.fill('0');
	out << setw(2) << t.hour << ':'
		<< setw(2) << t.minute << ':'
		<< setw(2) << t.second;
	out.fill(old_fill);
	return out;
}

istream &operator>>(istream &in, Time &t)
{
	int h = 0, m = 0, s = 0;
	in >> h >> m >> s;
	t.set(h, m, s);
	return in;
}

bool Time::operator==(const Time &other) const
{
	return (int)(*this) == (int)other;
}

bool Time::operator!=(const Time &other) const
{
	return (int)(*this) != (int)other;
}

bool Time::operator<(const Time &other) const
{
	return (int)(*this) < (int)other;
}

bool Time::operator<=(const Time &other) const
{
	return (int)(*this) <= (int)other;
}

bool Time::operator>(const Time &other) const
{
	return (int)(*this) > (int)other;
}

bool Time::operator>=(const Time &other) const
{
	return (int)(*this) >= (int)other;
}
