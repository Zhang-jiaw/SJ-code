
#pragma once

#include <climits>
#include "17-b1-TString.h"

class TStringAdv : public TString {
public:
	TStringAdv();
	TStringAdv(const char *p);
	TStringAdv(const TString &other);

	TStringAdv &assign(const TStringAdv &ts2);
	TStringAdv &assign(const char *p);

	TStringAdv &append(const TStringAdv &ts2);
	TStringAdv &append(const char *p);
	TStringAdv &append(char c);

	TStringAdv &insert(const TStringAdv &ts2, int pos);
	TStringAdv &insert(const char *p, int pos);
	TStringAdv &insert(char c, int pos);

	TStringAdv &erase(const TStringAdv &ts2);
	TStringAdv &erase(const char *p);
	TStringAdv &erase(char c);

	const TStringAdv substr(const int pos, const int sublen = INT_MAX) const;
	char &at(const int n);
	const char &at(const int n) const;
	int TStringAdvLen() const;
};

int TStringAdvLen(const TStringAdv &s);