#pragma once

#include <iostream>
using std::ostream;
using std::istream;
using std::cin;

/* 请补充需要的全局函数，需要的话声明在此处 */

/* 补充需要的宏定义、只读全局变量等，写在此处 */

/* 补全Date类的定义，所有成员函数及其它需要实现的，需要在此处先做声明 */
class Date {
private:
	int year;
	int month;
	int day;
	/* 请补充其它数据成员 */
public:
	/* 请补充需要的其它成员函数或友元函数等(可包含其它数据成员) */
	Date();						//缺省构造函数，2000.1.1
	Date(int y, int m, int d);	//构造函数，参数按年月日的顺序做合法性检查
	Date(int n);				//转换构造函数，参数为1900.1.1起的天数

	void set(int y, int m = 0, int d = 0);	//0的参数保持原值
	void get(int &y, int &m, int &d) const;
	void show() const;

	operator int() const;		//类型转换函数，转换为1900.1.1起的天数

	Date operator+(int n) const;
	friend Date operator+(int n, const Date &d);
	Date operator-(int n) const;
	int operator-(const Date &other) const;

	Date &operator++();
	Date operator++(int);
	Date &operator--();
	Date operator--(int);

	friend ostream &operator<<(ostream &out, const Date &d);
	friend istream &operator>>(istream &in, Date &d);

	bool operator==(const Date &other) const;
	bool operator!=(const Date &other) const;
	bool operator<(const Date &other) const;
	bool operator<=(const Date &other) const;
	bool operator>(const Date &other) const;
	bool operator>=(const Date &other) const;
};