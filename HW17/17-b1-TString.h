
#pragma once

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
using std::nothrow;
using std::istream;
using std::ostream;

class TString {
private:
	char *content;
	int   len;

	static int  safe_len(const char *p);
	static TString concat2(const char *a, int alen, const char *b, int blen);
	static void append_raw(TString &s, const char *p, int addlen);
	static void erase_first(TString &s, const char *sub, int sublen);
	static int  cmp(const TString &a, const char *b);

public:
	TString();
	TString(const char *p);
	TString(const TString &other);
	~TString();

	TString &operator=(const TString &other);
	TString &operator=(const char *p);


	int         length() const;
	const char *c_str() const;
	const char *get_content() const;
	TString    &set(const char *p);
	TString    &set(const TString &other);

	char       &operator[](int i);
	const char &operator[](int i) const;

	TString operator-(const TString &rhs) const;
	TString operator-(const char *rhs) const;
	TString operator-(char rhs) const;

	TString operator*(int n) const;
	TString operator!() const;

	friend ostream &operator<<(ostream &out, const TString &s);
	friend istream &operator>>(istream &in, TString &s);

	friend TString operator+(const TString &a, const TString &b);
	friend TString operator+(const TString &a, const char *b);
	friend TString operator+(const char *a, const TString &b);
	friend TString operator+(const TString &a, char b);
	friend TString operator+(char a, const TString &b);

	friend TString &operator+=(TString &a, const TString &b);
	friend TString &operator+=(TString &a, const char *b);
	friend TString &operator+=(TString &a, char b);

	friend TString &operator-=(TString &a, const TString &b);
	friend TString &operator-=(TString &a, const char *b);
	friend TString &operator-=(TString &a, char b);

	friend TString &operator*=(TString &a, int n);

	friend bool operator>(const TString &a, const TString &b);
	friend bool operator>=(const TString &a, const TString &b);
	friend bool operator<(const TString &a, const TString &b);
	friend bool operator<=(const TString &a, const TString &b);
	friend bool operator==(const TString &a, const TString &b);
	friend bool operator!=(const TString &a, const TString &b);

	friend bool operator>(const TString &a, const char *b);
	friend bool operator>=(const TString &a, const char *b);
	friend bool operator<(const TString &a, const char *b);
	friend bool operator<=(const TString &a, const char *b);
	friend bool operator==(const TString &a, const char *b);
	friend bool operator!=(const TString &a, const char *b);

	friend bool operator>(const char *a, const TString &b);
	friend bool operator>=(const char *a, const TString &b);
	friend bool operator<(const char *a, const TString &b);
	friend bool operator<=(const char *a, const TString &b);
	friend bool operator==(const char *a, const TString &b);
	friend bool operator!=(const char *a, const TString &b);
};

int TStringLen(const TString &s);
