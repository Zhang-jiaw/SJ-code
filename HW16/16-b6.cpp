
#include <iostream>
#include <string>
#include "16-b6.h"

using std::istream;
using std::ostream;

static int week_norm(int v)
{
	v %= 7;
	if (v < 0)
		v += 7;
	return v;
}

ostream &operator<<(ostream &out, week w)
{
	static const char *names[7] = {
		"星期日", "星期一", "星期二", "星期三",
		"星期四", "星期五", "星期六"
	};

	int v = static_cast<int>(w);
	if (v < 0 || v > 6)
		out << "错误";
	else
		out << names[v];

	return out;
}

istream &operator>>(istream &in, week &w)
{
	static const char *keys[7] = {
		"sun", "mon", "tue", "wed", "thu", "fri", "sat"
	};

	std::string token;
	in >> token;

	for (size_t i = 0; i < token.size(); i++) {
		char c = token[i];
		if (c >= 'A' && c <= 'Z')
			token[i] = static_cast<char>(c - 'A' + 'a');
	}

	int idx = -1;
	for (int i = 0; i < 7; i++) {
		if (token == keys[i]) {
			idx = i;
			break;
		}
	}

	w = (idx >= 0) ? static_cast<week>(idx) : static_cast<week>(7);
	return in;
}

week &operator++(week &w)
{
	w = static_cast<week>(week_norm(static_cast<int>(w) + 1));
	return w;
}

week operator++(week &w, int)
{
	week old = w;
	w = static_cast<week>(week_norm(static_cast<int>(w) + 1));
	return old;
}

week &operator--(week &w)
{
	w = static_cast<week>(week_norm(static_cast<int>(w) - 1));
	return w;
}

week operator--(week &w, int)
{
	week old = w;
	w = static_cast<week>(week_norm(static_cast<int>(w) - 1));
	return old;
}

week operator+(week w, int n)
{
	return static_cast<week>(week_norm(static_cast<int>(w) + n));
}

week operator-(week w, int n)
{
	return static_cast<week>(week_norm(static_cast<int>(w) - n));
}

week &operator+=(week &w, int n)
{
	w = static_cast<week>(week_norm(static_cast<int>(w) + n));
	return w;
}

week &operator-=(week &w, int n)
{
	w = static_cast<week>(week_norm(static_cast<int>(w) - n));
	return w;
}
