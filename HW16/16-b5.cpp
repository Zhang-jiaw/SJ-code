
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string.h>
#include <ctype.h>
#include <new>
#include "16-b5.h"

using std::cin;
using std::cout;
using std::endl;
using std::istream;
using std::ostream;

/* ==================== 私有静态辅助函数 ==================== */

int TString::safe_len(const char *p)
{
	return p == nullptr ? 0 : (int)strlen(p);
}

TString TString::concat2(const char *a, int alen, const char *b, int blen)
{
	TString r;
	int n = alen + blen;
	if (n <= 0)
		return r;

	char *p = new(nothrow) char[n + 1];
	if (p == nullptr)
		return r;

	if (alen > 0)
		memcpy(p, a, alen);
	if (blen > 0)
		memcpy(p + alen, b, blen);
	p[n] = '\0';

	r.content = p;
	r.len = n;
	return r;
}

void TString::append_raw(TString &s, const char *p, int addlen)
{
	if (addlen <= 0 || p == nullptr)
		return;

	int n = s.len + addlen;
	char *np = new(nothrow) char[n + 1];
	if (np == nullptr) {
		delete[] s.content;
		s.content = nullptr;
		s.len = 0;
		return;
	}

	if (s.len > 0)
		memcpy(np, s.content, s.len);
	memcpy(np + s.len, p, addlen);
	np[n] = '\0';

	delete[] s.content;
	s.content = np;
	s.len = n;
}

void TString::erase_first(TString &s, const char *sub, int sublen)
{
	if (s.len <= 0 || sublen <= 0 || sub == nullptr || s.content == nullptr)
		return;

	const char *pos = strstr(s.content, sub);
	if (pos == nullptr)
		return;

	int prefix = (int)(pos - s.content);
	int suffix = s.len - prefix - sublen;
	int n = s.len - sublen;

	char *np = new(nothrow) char[n + 1];
	if (np == nullptr) {
		delete[] s.content;
		s.content = nullptr;
		s.len = 0;
		return;
	}

	if (prefix > 0)
		memcpy(np, s.content, prefix);
	if (suffix > 0)
		memcpy(np + prefix, s.content + prefix + sublen, suffix);
	np[n] = '\0';

	delete[] s.content;
	s.content = np;
	s.len = n;
}

int TString::cmp(const TString &a, const char *b)
{
	const char *pa = a.content ? a.content : "";
	const char *pb = b ? b : "";
	return strcmp(pa, pb);
}

/* ==================== 构造 / 析构 / 赋值 ==================== */

TString::TString()
	: content(nullptr), len(0)
{
}

TString::TString(const char *p)
	: content(nullptr), len(0)
{
	if (p == nullptr || *p == '\0')
		return;

	len = (int)strlen(p);
	content = new(nothrow) char[len + 1];
	if (content == nullptr) {
		len = 0;
		return;
	}
	memcpy(content, p, len + 1);
}

TString::TString(const TString &other)
	: content(nullptr), len(0)
{
	if (other.len <= 0 || other.content == nullptr)
		return;

	len = other.len;
	content = new(nothrow) char[len + 1];
	if (content == nullptr) {
		len = 0;
		return;
	}
	memcpy(content, other.content, len + 1);
}

TString::~TString()
{
	delete[] content;
}

TString &TString::operator=(const TString &other)
{
	if (this == &other)
		return *this;

	delete[] content;
	content = nullptr;
	len = 0;

	if (other.len > 0 && other.content != nullptr) {
		len = other.len;
		content = new(nothrow) char[len + 1];
		if (content == nullptr) {
			len = 0;
			return *this;
		}
		memcpy(content, other.content, len + 1);
	}
	return *this;
}

TString &TString::operator=(const char *p)
{
	delete[] content;
	content = nullptr;
	len = 0;

	if (p != nullptr && *p != '\0') {
		len = (int)strlen(p);
		content = new(nothrow) char[len + 1];
		if (content == nullptr) {
			len = 0;
			return *this;
		}
		memcpy(content, p, len + 1);
	}
	return *this;
}

/* ==================== append 追加 ==================== */

TString &TString::append(const TString &other)
{
	append_raw(*this, other.c_str(), other.len);
	return *this;
}

TString &TString::append(const char *p)
{
	append_raw(*this, p, safe_len(p));
	return *this;
}

TString &TString::append(char c)
{
	char tmp[2] = { c, '\0' };
	append_raw(*this, tmp, 1);
	return *this;
}

/* ==================== 长度 / 取串 / 下标 ==================== */

int TString::length() const
{
	return len;
}

const char *TString::c_str() const
{
	return content ? content : "";
}

char &TString::operator[](int i)
{
	return content[i];
}

const char &TString::operator[](int i) const
{
	return content[i];
}

/* ==================== 输入 / 输出 ==================== */

ostream &operator<<(ostream &out, const TString &s)
{
	if (s.len == 0 || s.content == nullptr)
		out << "<EMPTY>";
	else
		out << s.content;
	return out;
}

istream &operator>>(istream &in, TString &s)
{
	char ch;

	do {
		if (!in.get(ch)) {
			s = TString();
			return in;
		}
	} while (isspace((unsigned char)ch));

	int cap = 64;
	int n = 0;
	char *buf = new(nothrow) char[cap];
	if (buf == nullptr) {
		s = TString();
		return in;
	}

	while (true) {
		if (n + 1 >= cap) {
			int nc = cap * 2;
			char *nb = new(nothrow) char[nc];
			if (nb == nullptr) {
				delete[] buf;
				s = TString();
				return in;
			}
			memcpy(nb, buf, n);
			delete[] buf;
			buf = nb;
			cap = nc;
		}

		buf[n++] = ch;

		if (!in.get(ch))
			break;
		if (isspace((unsigned char)ch)) {
			in.putback(ch);
			break;
		}
	}

	buf[n] = '\0';
	s = buf;
	delete[] buf;
	return in;
}

/* ==================== 连接 + ==================== */

TString operator+(const TString &a, const TString &b)
{
	return TString::concat2(a.content, a.len, b.content, b.len);
}

TString operator+(const TString &a, const char *b)
{
	return TString::concat2(a.content, a.len, b, TString::safe_len(b));
}

TString operator+(const char *a, const TString &b)
{
	return TString::concat2(a, TString::safe_len(a), b.content, b.len);
}

TString operator+(const TString &a, char b)
{
	char tmp[2] = { b, '\0' };
	return TString::concat2(a.content, a.len, tmp, 1);
}

TString operator+(char a, const TString &b)
{
	char tmp[2] = { a, '\0' };
	return TString::concat2(tmp, 1, b.content, b.len);
}

/* ==================== 自连接 += ==================== */

TString &operator+=(TString &a, const TString &b)
{
	TString::append_raw(a, b.c_str(), b.len);
	return a;
}

TString &operator+=(TString &a, const char *b)
{
	TString::append_raw(a, b, TString::safe_len(b));
	return a;
}

TString &operator+=(TString &a, char b)
{
	char tmp[2] = { b, '\0' };
	TString::append_raw(a, tmp, 1);
	return a;
}

/* ==================== 删除 - ==================== */

TString TString::operator-(const TString &rhs) const
{
	TString r(*this);
	erase_first(r, rhs.c_str(), rhs.len);
	return r;
}

TString TString::operator-(const char *rhs) const
{
	TString r(*this);
	erase_first(r, rhs, safe_len(rhs));
	return r;
}

TString TString::operator-(char rhs) const
{
	TString r(*this);
	char tmp[2] = { rhs, '\0' };
	erase_first(r, tmp, 1);
	return r;
}

/* ==================== 自删除 -= ==================== */

TString &operator-=(TString &a, const TString &b)
{
	TString::erase_first(a, b.c_str(), b.len);
	return a;
}

TString &operator-=(TString &a, const char *b)
{
	TString::erase_first(a, b, TString::safe_len(b));
	return a;
}

TString &operator-=(TString &a, char b)
{
	char tmp[2] = { b, '\0' };
	TString::erase_first(a, tmp, 1);
	return a;
}

/* ==================== 复制 * / 自复制 *= ==================== */

TString TString::operator*(int n) const
{
	TString r;
	if (n <= 0 || len <= 0 || content == nullptr)
		return r;

	int total = len * n;
	r.content = new(nothrow) char[total + 1];
	if (r.content == nullptr)
		return r;

	for (int k = 0; k < n; k++)
		memcpy(r.content + k * len, content, len);
	r.content[total] = '\0';
	r.len = total;
	return r;
}

TString &operator*=(TString &a, int n)
{
	if (n <= 0 || a.len <= 0 || a.content == nullptr) {
		a = TString();
		return a;
	}

	int total = a.len * n;
	char *np = new(nothrow) char[total + 1];
	if (np == nullptr) {
		delete[] a.content;
		a.content = nullptr;
		a.len = 0;
		return a;
	}

	for (int k = 0; k < n; k++)
		memcpy(np + k * a.len, a.content, a.len);
	np[total] = '\0';

	delete[] a.content;
	a.content = np;
	a.len = total;
	return a;
}

/* ==================== 反转 ! ==================== */

TString TString::operator!() const
{
	TString r;
	if (len <= 0 || content == nullptr)
		return r;

	r.content = new(nothrow) char[len + 1];
	if (r.content == nullptr)
		return r;

	for (int i = 0; i < len; i++)
		r.content[i] = content[len - 1 - i];
	r.content[len] = '\0';
	r.len = len;
	return r;
}

/* ==================== 比较运算 ==================== */

bool operator>(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) > 0;
}

bool operator>=(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) >= 0;
}

bool operator<(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) < 0;
}

bool operator<=(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) <= 0;
}

bool operator==(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) == 0;
}

bool operator!=(const TString &a, const TString &b)
{
	return TString::cmp(a, b.c_str()) != 0;
}

bool operator>(const TString &a, const char *b)
{
	return TString::cmp(a, b) > 0;
}

bool operator>=(const TString &a, const char *b)
{
	return TString::cmp(a, b) >= 0;
}

bool operator<(const TString &a, const char *b)
{
	return TString::cmp(a, b) < 0;
}

bool operator<=(const TString &a, const char *b)
{
	return TString::cmp(a, b) <= 0;
}

bool operator==(const TString &a, const char *b)
{
	return TString::cmp(a, b) == 0;
}

bool operator!=(const TString &a, const char *b)
{
	return TString::cmp(a, b) != 0;
}

bool operator>(const char *a, const TString &b)
{
	return TString::cmp(b, a) < 0;
}

bool operator>=(const char *a, const TString &b)
{
	return TString::cmp(b, a) <= 0;
}

bool operator<(const char *a, const TString &b)
{
	return TString::cmp(b, a) > 0;
}

bool operator<=(const char *a, const TString &b)
{
	return TString::cmp(b, a) >= 0;
}

bool operator==(const char *a, const TString &b)
{
	return TString::cmp(b, a) == 0;
}

bool operator!=(const char *a, const TString &b)
{
	return TString::cmp(b, a) != 0;
}

/* ==================== 全局长度函数 ==================== */

int TStringLen(const TString &s)
{
	return s.length();
}
