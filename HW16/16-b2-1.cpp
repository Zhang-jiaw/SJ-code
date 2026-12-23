#include <iostream>
using namespace std;

#include "16-b2-1.h" //16-b2-1.h在编译时会被替换，不需要提交，自己测试时可以随意改动

class matrix {
private:
	int value[ROW][COL];
	//此处之外不允许有其它数据成员
public:
	matrix();						//缺省构造函数，全部初始化为0
	matrix(const int(*p)[COL]);		//构造函数，用于数组初始化

#if OPERATOR_IS_MENBER_FUNCTION
	//重载+的成员函数实现方式的声明
	matrix operator+(const matrix& other) const;
#else
	//重载+的友元函数实现方式的声明
	friend matrix operator+(const matrix& m1, const matrix& m2);
#endif

	/* ----此处仅允许添加必须的成员函数的声明或友元函数的声明（不允许添加数据成员）---- */
	friend ostream& operator<<(ostream& out, const matrix& m);
	friend istream& operator>>(istream& in, matrix& m);
};

/* ---- 此处给出成员函数及友元函数的实现（operator+的两种实现方式要求支持条件编译 ---- */

matrix::matrix()
{
	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			value[i][j] = 0;
}

matrix::matrix(const int(*p)[COL])
{
	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			value[i][j] = p[i][j];
}

#if OPERATOR_IS_MENBER_FUNCTION
//重载+的成员函数方式的实现
matrix matrix::operator+(const matrix& other) const
{
	matrix result;

	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			result.value[i][j] = value[i][j] + other.value[i][j];

	return result;
}

#else
//重载+的友元函数方式的实现
matrix operator+(const matrix& m1, const matrix& m2)
{
	matrix result;

	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			result.value[i][j] = m1.value[i][j] + m2.value[i][j];

	return result;
}

#endif

ostream& operator<<(ostream& out, const matrix& m)
{
	for (int i = 0; i < ROW; i++) {
		for (int j = 0; j < COL; j++)
			out << m.value[i][j] << ' ';
		out << endl;
	}
	return out;
}

istream& operator>>(istream& in, matrix& m)
{
	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
			in >> m.value[i][j];
	return in;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：main函数不准动
***************************************************************************/
int main()
{
//	int a[ROW][COL] = { { 1,2,3 },{ 4,5,6 } };
//	int b[ROW][COL] = { { 2,4,6 },{ 3,6,9 } };
//   a/b两个二维数组在16-b2-1.h中，作业检查时会被替换

	matrix m1(a), m2(b), m3; //m3的初值为全0

	/* 测试为初值赋值 */
	cout << "初始矩阵m1的值" << endl;
	cout << m1 << endl;
	cout << "初始矩阵m2的值" << endl;
	cout << m2 << endl;

	m3 = m1 + m2;
	cout << "相加后矩阵m3的值" << endl;
	cout << m3 << endl;

	cout << "------------------" << endl;

	/* 测试为键盘输入赋值 */
	cout << "请输入初始矩阵m1" << endl;
	cin >> m1;
	cout << "请输入初始矩阵m2" << endl;
	cin >> m2;

	cout << "初始矩阵m1的值" << endl;
	cout << m1 << endl;
	cout << "初始矩阵m2的值" << endl;
	cout << m2 << endl;
	cout << "相加后矩阵m3的值" << endl;
	cout << (m3 = m1 + m2) << endl;

	return 0;
}
