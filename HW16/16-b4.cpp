#include <iostream>
#include "16-b4.h"
using namespace std;

/* 如果有需要的其它全局函数的实现，可以写于此处 */
/* 年份是否为闰年 */
static bool is_leap(int y)
{
	return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

/* 指定年份的天数 */
static int days_of_year(int y)
{
	return is_leap(y) ? 366 : 365;
}

/* 指定年月天数，调用前保证月份合法(1-12) */
static int days_of_month(int y, int m)
{
	static const int dim[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return (m == 2) ? (is_leap(y) ? 29 : 28) : dim[m - 1];
}

/* 日期转1900.1.1起的天数，调用前保证日期合法 */
static int date_to_days(int y, int m, int d)
{
	int n = 1;

	for (int i = 1900; i < y; i++)
		n += days_of_year(i);
	for (int i = 1; i < m; i++)
		n += days_of_month(y, i);
	n += d - 1;

	return n;
}

/* 1900.1.1起的天数转日期，超出限定范围按上下限处理 */
static void days_to_date(int n, int &y, int &m, int &d)
{
	if (n <= 1) {
		y = 1900;
		m = 1;
		d = 1;
		return;
	}
	if (n >= 73049) {
		y = 2099;
		m = 12;
		d = 31;
		return;
	}

	y = 1900;
	while (n > days_of_year(y)) {
		n -= days_of_year(y);
		y++;
	}
	m = 1;
	while (n > days_of_month(y, m)) {
		n -= days_of_month(y, m);
		m++;
	}
	d = n;
}

/* 给出 Date 类的所有成员函数的体外实现 */
Date::Date() : year(2000), month(1), day(1)
{
}

/* 非法的判断按年月日的顺序进行处理 */
Date::Date(int y, int m, int d)
{
	if (y < 1900 || y > 2099)
		y = 2000;
	if (m < 1 || m > 12)
		m = 1;
	if (d < 1 || d > days_of_month(y, m))
		d = 1;

	year = y;
	month = m;
	day = d;
}

Date::Date(int n)
{
	days_to_date(n, year, month, day);
}

void Date::set(int y, int m, int d)
{
	if (y != 0) {
		if (y < 1900 || y > 2099)
			y = 2000;
		year = y;
	}
	if (m != 0) {
		if (m < 1 || m > 12)
			m = 1;
		month = m;
	}
	if (d != 0) {
		if (d < 1 || d > days_of_month(year, month))
			d = 1;
		day = d;
	}
	else {
		/* 保持不变的日也要按新的年月重新检查合法性 */
		if (day > days_of_month(year, month))
			day = 1;
	}
}

void Date::get(int &y, int &m, int &d) const
{
	y = year;
	m = month;
	d = day;
}

void Date::show() const
{
	cout << year << "年" << month << "月" << day << "日";
}

Date::operator int() const
{
	return date_to_days(year, month, day);
}

Date Date::operator+(int n) const
{
	return Date(int(*this) + n);
}

Date operator+(int n, const Date &d)
{
	return Date(int(d) + n);
}

Date Date::operator-(int n) const
{
	return Date(int(*this) - n);
}

int Date::operator-(const Date &other) const
{
	return int(*this) - int(other);
}

Date &Date::operator++()
{
	*this = Date(int(*this) + 1);
	return *this;
}

Date Date::operator++(int)
{
	Date old = *this;
	*this = Date(int(*this) + 1);
	return old;
}

Date &Date::operator--()
{
	*this = Date(int(*this) - 1);
	return *this;
}

Date Date::operator--(int)
{
	Date old = *this;
	*this = Date(int(*this) - 1);
	return old;
}

ostream &operator<<(ostream &out, const Date &d)
{
	out << d.year << "年" << d.month << "月" << d.day << "日";
	return out;
}

istream &operator>>(istream &in, Date &d)
{
	int y, m, dd;

	in >> y >> m >> dd;

	if (y < 1900 || y > 2099)
		y = 2000;
	if (m < 1 || m > 12)
		m = 1;
	if (dd < 1 || dd > days_of_month(y, m))
		dd = 1;

	d.year = y;
	d.month = m;
	d.day = dd;

	return in;
}

bool Date::operator==(const Date &other) const
{
	return int(*this) == int(other);
}

bool Date::operator!=(const Date &other) const
{
	return int(*this) != int(other);
}

bool Date::operator<(const Date &other) const
{
	return int(*this) < int(other);
}

bool Date::operator<=(const Date &other) const
{
	return int(*this) <= int(other);
}

bool Date::operator>(const Date &other) const
{
	return int(*this) > int(other);
}

bool Date::operator>=(const Date &other) const
{
	return int(*this) >= int(other);
}
