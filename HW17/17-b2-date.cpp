
#include <iostream>
#include <iomanip>
#include "17-b2-date.h"
using namespace std;

static const int DATE_CYCLE = 73049;
static const int DATE_MAX_INDEX = 73048;

static bool is_leap(int y)
{
	return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static int days_of_year(int y)
{
	return is_leap(y) ? 366 : 365;
}

static int days_of_month(int y, int m)
{
	static const int dim[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	return m == 2 ? (is_leap(y) ? 29 : 28) : dim[m - 1];
}

static bool valid_date(int y, int m, int d)
{
	if (y < 1900 || y > 2099 || m < 1 || m > 12)
		return false;
	return d >= 1 && d <= days_of_month(y, m);
}

static long long date_to_index(int y, int m, int d)
{
	long long n = 0;

	for (int i = 1900; i < y; i++)
		n += days_of_year(i);
	for (int i = 1; i < m; i++)
		n += days_of_month(y, i);
	n += d - 1;
	return n;
}

static long long normalize_index(long long n)
{
	n %= DATE_CYCLE;
	if (n < 0)
		n += DATE_CYCLE;
	return n;
}

static void index_to_date(long long n, int &y, int &m, int &d)
{
	n = normalize_index(n);
	y = 1900;
	while (n >= days_of_year(y)) {
		n -= days_of_year(y);
		y++;
	}

	m = 1;
	while (n >= days_of_month(y, m)) {
		n -= days_of_month(y, m);
		m++;
	}
	d = (int)n + 1;
}

void Date::set_by_index(long long n)
{
	index_to_date(n, year, month, day);
}

Date::Date()
	: year(1900), month(1), day(1)
{
}

Date::Date(int y, int m, int d)
	: year(1900), month(1), day(1)
{
	set(y, m, d);
}

Date::Date(int n)
	: year(1900), month(1), day(1)
{
	set_by_index(n);
}

void Date::set(int y, int m, int d)
{
	if (!valid_date(y, m, d)) {
		year = 1900;
		month = 1;
		day = 1;
		return;
	}
	year = y;
	month = m;
	day = d;
}

void Date::get(int &y, int &m, int &d) const
{
	y = year;
	m = month;
	d = day;
}

void Date::show() const
{
	cout << *this << endl;
}

Date::operator int() const
{
	return (int)date_to_index(year, month, day);
}

Date Date::operator+(int n) const
{
	Date result;
	result.set_by_index((long long)(int)(*this) + n);
	return result;
}

Date operator+(int n, const Date &d)
{
	return d + n;
}

Date Date::operator-(int n) const
{
	Date result;
	result.set_by_index((long long)(int)(*this) - n);
	return result;
}

int Date::operator-(const Date &other) const
{
	return (int)(*this) - (int)other;
}

Date &Date::operator++()
{
	set_by_index((long long)(int)(*this) + 1);
	return *this;
}

Date Date::operator++(int)
{
	Date old(*this);
	++*this;
	return old;
}

Date &Date::operator--()
{
	set_by_index((long long)(int)(*this) - 1);
	return *this;
}

Date Date::operator--(int)
{
	Date old(*this);
	--*this;
	return old;
}

ostream &operator<<(ostream &out, const Date &d)
{
	char old_fill = out.fill('0');
	out << setw(4) << d.year << '-'
		<< setw(2) << d.month << '-'
		<< setw(2) << d.day;
	out.fill(old_fill);
	return out;
}

istream &operator>>(istream &in, Date &d)
{
	int y = 0, m = 0, day = 0;
	in >> y >> m >> day;
	d.set(y, m, day);
	return in;
}

bool Date::operator==(const Date &other) const
{
	return (int)(*this) == (int)other;
}

bool Date::operator!=(const Date &other) const
{
	return (int)(*this) != (int)other;
}

bool Date::operator<(const Date &other) const
{
	return (int)(*this) < (int)other;
}

bool Date::operator<=(const Date &other) const
{
	return (int)(*this) <= (int)other;
}

bool Date::operator>(const Date &other) const
{
	return (int)(*this) > (int)other;
}

bool Date::operator>=(const Date &other) const
{
	return (int)(*this) >= (int)other;
}
