
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "17-b1-TStringAdv.h"

TStringAdv::TStringAdv()
	: TString()
{
}

TStringAdv::TStringAdv(const char *p)
	: TString(p)
{
}

TStringAdv::TStringAdv(const TString &other)
	: TString(other)
{
}

TStringAdv &TStringAdv::assign(const TStringAdv &ts2)
{
	TString::operator=(static_cast<const TString &>(ts2));
	return *this;
}

TStringAdv &TStringAdv::assign(const char *p)
{
	TString::operator=(p);
	return *this;
}

TStringAdv &TStringAdv::append(const TStringAdv &ts2)
{
	*this += ts2;
	return *this;
}

TStringAdv &TStringAdv::append(const char *p)
{
	*this += p;
	return *this;
}

TStringAdv &TStringAdv::append(char c)
{
	*this += c;
	return *this;
}

TStringAdv &TStringAdv::insert(const TStringAdv &ts2, int pos)
{
	int n = length();

	if (pos < 1 || pos > n + 1 || ts2.length() == 0)
		return *this;

	TStringAdv left = substr(1, pos - 1);
	TStringAdv right = substr(pos);

	left.append(ts2);
	left.append(right);
	assign(left);
	return *this;
}

TStringAdv &TStringAdv::insert(const char *p, int pos)
{
	int n = length();

	if (p == nullptr || *p == '\0' || pos < 1 || pos > n + 1)
		return *this;

	TStringAdv left = substr(1, pos - 1);
	TStringAdv right = substr(pos);

	left.append(p);
	left.append(right);
	assign(left);
	return *this;
}

TStringAdv &TStringAdv::insert(char c, int pos)
{
	int n = length();

	if (pos < 1 || pos > n + 1)
		return *this;

	if (c == '\0') {
		if (pos == 1)
			assign("");
		else
			assign(substr(1, pos - 1));
		return *this;
	}

	TStringAdv left = substr(1, pos - 1);
	TStringAdv right = substr(pos);

	left.append(c);
	left.append(right);
	assign(left);
	return *this;
}

TStringAdv &TStringAdv::erase(const TStringAdv &ts2)
{
	*this -= ts2;
	return *this;
}

TStringAdv &TStringAdv::erase(const char *p)
{
	if (p == nullptr || *p == '\0')
		return *this;
	*this -= p;
	return *this;
}

TStringAdv &TStringAdv::erase(char c)
{
	if (c == '\0')
		return *this;
	*this -= c;
	return *this;
}

const TStringAdv TStringAdv::substr(const int pos, const int sublen) const
{
	TStringAdv result;
	int n = length();

	if (pos < 1 || pos > n || sublen <= 0)
		return result;

	long long available = (long long)n - pos + 1;
	long long count = available < sublen ? available : sublen;

	for (int i = 0; i < (int)count; i++)
		result.append((*this)[pos - 1 + i]);

	return result;
}

char &TStringAdv::at(const int n)
{
	return (*this)[n];
}

const char &TStringAdv::at(const int n) const
{
	return (*this)[n];
}

int TStringAdv::TStringAdvLen() const
{
	return length();
}

int TStringAdvLen(const TStringAdv &s)
{
	return s.length();
}