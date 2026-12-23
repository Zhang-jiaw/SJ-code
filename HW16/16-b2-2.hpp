#pragma once

#include <iostream>
#include <string>
using namespace std;

/* 模板方式实现的矩阵类：数据类型/行数/列数均可变 */
template <typename T, int ROW, int COL>
class matrix {
private:
	T value[ROW][COL];
	//此处之外不允许有其它数据成员
public:
	matrix();	//缺省构造函数，全部初始化为T()（int/double为0，string为空串）

	matrix operator+(const matrix& other) const;

	/* ----此处仅允许添加必须的成员函数的声明或友元函数的声明（不允许添加数据成员）---- */
	template <typename T2, int ROW2, int COL2>
	friend ostream& operator<<(ostream& out, const matrix<T2, ROW2, COL2>& m);

	template <typename T2, int ROW2, int COL2>
	friend istream& operator>>(istream& in, matrix<T2, ROW2, COL2>& m);
};

template <typename T, int ROW, int COL>
matrix<T, ROW, COL>::matrix()
{
	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			value[i][j] = T();
}

template <typename T, int ROW, int COL>
matrix<T, ROW, COL> matrix<T, ROW, COL>::operator+(const matrix& other) const
{
	matrix result;

	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			result.value[i][j] = value[i][j] + other.value[i][j];

	return result;
}

template <typename T, int ROW, int COL>
ostream& operator<<(ostream& out, const matrix<T, ROW, COL>& m)
{
	for (int i = 0; i < ROW; i++) {
		for (int j = 0; j < COL; j++)
			out << m.value[i][j] << ' ';
		out << endl;
	}
	return out;
}

template <typename T, int ROW, int COL>
istream& operator>>(istream& in, matrix<T, ROW, COL>& m)
{
	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			in >> m.value[i][j];
	return in;
}
