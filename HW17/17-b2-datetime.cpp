
#include <iostream>
#include "17-b2-datetime.h"
using namespace std;

static const long long SECONDS_PER_DAY = 86400LL;
static const long long DATETIME_CYCLE = 6311433600LL;

static long long normalize_total(long long n)
{
	n %= DATETIME_CYCLE;
	if (n < 0)
		n += DATETIME_CYCLE;
	return n;
}

DateTime::DateTime()
	: Date(), Time()
{
}

DateTime::DateTime(int y, int m, int d, int h, int mi, int s)
	: Date(y, m, d), Time(h, mi, s)
{
	if (year != y || month != m || day != d ||
		hour != h || minute != mi || second != s) {
		Date::operator=(Date());
		Time::operator=(Time());
	}
}

DateTime::DateTime(long long n)
	: Date(), Time()
{
	long long v = normalize_total(n);
	Date::operator=(Date((int)(v / SECONDS_PER_DAY)));
	Time::operator=(Time((int)(v % SECONDS_PER_DAY)));
}

void DateTime::set(int y, int m, int d, int h, int mi, int s)
{
	Date nd(y, m, d);
	Time nt(h, mi, s);
	int yy, mm, dd, hh, mmi, ss;

	nd.get(yy, mm, dd);
	nt.get(hh, mmi, ss);

	if (yy != y || mm != m || dd != d || hh != h || mmi != mi || ss != s) {
		Date::operator=(Date());
		Time::operator=(Time());
		return;
	}

	Date::operator=(nd);
	Time::operator=(nt);
}

void DateTime::get(int &y, int &m, int &d, int &h, int &mi, int &s) const
{
	Date::get(y, m, d);
	Time::get(h, mi, s);
}

void DateTime::show() const
{
	cout << *this << endl;
}

DateTime::operator long long() const
{
	long long d = static_cast<int>(static_cast<const Date &>(*this));
	long long t = static_cast<int>(static_cast<const Time &>(*this));
	return d * SECONDS_PER_DAY + t;
}

DateTime DateTime::operator+(int n) const
{
	return *this + (long long)n;
}

DateTime DateTime::operator+(long long n) const
{
	long long add = n % DATETIME_CYCLE;
	return DateTime((long long)(*this) + add);
}

DateTime operator+(int n, const DateTime &dt)
{
	return dt + (long long)n;
}

DateTime operator+(long long n, const DateTime &dt)
{
	return dt + n;
}

DateTime DateTime::operator-(int n) const
{
	return *this - (long long)n;
}

DateTime DateTime::operator-(long long n) const
{
	long long sub = n % DATETIME_CYCLE;
	return DateTime((long long)(*this) - sub);
}

long long DateTime::operator-(const DateTime &other) const
{
	return (long long)(*this) - (long long)other;
}

DateTime &DateTime::operator++()
{
	*this = DateTime((long long)(*this) + 1);
	return *this;
}

DateTime DateTime::operator++(int)
{
	DateTime old(*this);
	++*this;
	return old;
}

DateTime &DateTime::operator--()
{
	*this = DateTime((long long)(*this) - 1);
	return *this;
}

DateTime DateTime::operator--(int)
{
	DateTime old(*this);
	--*this;
	return old;
}

ostream &operator<<(ostream &out, const DateTime &dt)
{
	out << static_cast<const Date &>(dt) << ' ' << static_cast<const Time &>(dt);
	return out;
}

istream &operator>>(istream &in, DateTime &dt)
{
	int y = 0, m = 0, d = 0, h = 0, mi = 0, s = 0;
	in >> y >> m >> d >> h >> mi >> s;
	dt.set(y, m, d, h, mi, s);
	return in;
}

bool DateTime::operator==(const DateTime &other) const
{
	return (long long)(*this) == (long long)other;
}

bool DateTime::operator!=(const DateTime &other) const
{
	return (long long)(*this) != (long long)other;
}

bool DateTime::operator<(const DateTime &other) const
{
	return (long long)(*this) < (long long)other;
}

bool DateTime::operator<=(const DateTime &other) const
{
	return (long long)(*this) <= (long long)other;
}

bool DateTime::operator>(const DateTime &other) const
{
	return (long long)(*this) > (long long)other;
}

bool DateTime::operator>=(const DateTime &other) const
{
	return (long long)(*this) >= (long long)other;
}