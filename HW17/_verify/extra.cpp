#include <cassert>
#include <climits>
#include <cstring>
#include <iostream>
#include "17-b1-TStringAdv.h"
#include "17-b2-datetime.h"
using namespace std;

int main()
{
	TStringAdv s("abc");
	s.insert(s, 2);
	assert(strcmp(s.c_str(), "aabcbc") == 0);

	s = "abcdef";
	s.insert(s.c_str() + 1, 3);
	assert(strcmp(s.c_str(), "abbcdefcdef") == 0);

	s = "abcdef";
	s.assign(s);
	assert(strcmp(s.c_str(), "abcdef") == 0);

	s.erase(s);
	assert(s.length() == 0 && strcmp(s.c_str(), "") == 0);

	TStringAdv t = TStringAdv("x") + "y";
	assert(strcmp(t.c_str(), "xy") == 0);
	t = t + "!";
	assert(strcmp(t.c_str(), "xy!") == 0);
	assert(TStringAdvLen(t) == 3);

	DateTime dt(2025, 12, 19, 10, 11, 12);
	DateTime d2 = dt + 3661;
	assert((long long)d2 == 3975131533LL);
	DateTime d3 = 3661 + dt;
	assert(d3 == d2);
	DateTime d4 = dt - 13;
	assert((long long)d4 == 3975127859LL);
	DateTime d5 = dt + 6311433600LL * 12;
	assert(d5 == dt);
	DateTime d6 = dt - 6311433600LL * 8;
	assert(d6 == dt);
	assert(sizeof(DateTime) <= sizeof(Date) + sizeof(Time));
	assert((long long)DateTime(LLONG_MIN) == 4028689792LL);
	assert((long long)DateTime(LLONG_MAX) == 2282743807LL);

	Date d(2099, 12, 31);
	assert((long long)(int)(d + 1) == 0LL);
	Time tm(23, 59, 59);
	assert((int)(tm + 1) == 0);

	cout << "extra tests passed" << endl;
	return 0;
}