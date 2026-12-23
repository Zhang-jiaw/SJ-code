#include <iostream>
#include <iomanip>
using namespace std;

const char* sp = "=====================================";

/***************************************************************************
  函数名称：matrix_print
  功    能：打印标题并按 R 行 C 列输出二维数组
  输入参数：title 标题；m 为对 R 行 C 列二维数组的引用
  返 回 值：无
  说    明：每个数字宽度为8，右对齐；函数模板适配任意数值类型与行列数
***************************************************************************/
template <typename T, int R, int C>
void matrix_print(const char* title, const T (&m)[R][C])
{
	cout << title << endl;
	for (int i = 0; i < R; i++)
	{
		for (int j = 0; j < C; j++)
		{
			cout << setw(8) << m[i][j];
		}
		cout << endl;
	}
	return;
}

/***************************************************************************
  函数名称：matrix_addition
  功    能：两个同型矩阵相加，结果放入 res
  输入参数：res 结果；a、b 为两个 R 行 C 列矩阵
  返 回 值：无
  说    明：函数模板适配任意数值类型与行列数
***************************************************************************/
template <typename Tr, typename T1, typename T2, int R, int C>
void matrix_addition(Tr (&res)[R][C], const T1 (&a)[R][C], const T2 (&b)[R][C])
{
	cout << "源矩阵1 : 行=" << R << " 列=" << C
	     << " 占用空间=" << sizeof(a) << "字节" << endl;
	cout << "源矩阵2 : 行=" << R << " 列=" << C
	     << " 占用空间=" << sizeof(b) << "字节" << endl;
	cout << "和矩阵  : 行=" << R << " 列=" << C
	     << " 占用空间=" << sizeof(res) << "字节" << endl;

	for (int i = 0; i < R; i++)
	{
		for (int j = 0; j < C; j++)
		{
			res[i][j] = static_cast<Tr>(a[i][j] + b[i][j]);
		}
	}
	return;
}


/***************************************************************************
  函数名称：matrix_multiplication
  功    能：矩阵 a(R 行 K 列) 与 b(K 行 C 列) 相乘，结果放入 res
  输入参数：res 结果(R 行 C 列)；a、b 为两个可相乘矩阵
  返 回 值：无
  说    明：函数模板适配任意数值类型与行列数；按结果类型逐累加项转换
***************************************************************************/
template <typename Tr, typename T1, typename T2, int R, int K, int C>
void matrix_multiplication(Tr (&res)[R][C], const T1 (&a)[R][K], const T2 (&b)[K][C])
{
	cout << "源矩阵1 : 行=" << R << " 列=" << K
	     << " 占用空间=" << sizeof(a) << "字节" << endl;
	cout << "源矩阵2 : 行=" << K << " 列=" << C
	     << " 占用空间=" << sizeof(b) << "字节" << endl;
	cout << "积矩阵  : 行=" << R << " 列=" << C
	     << " 占用空间=" << sizeof(res) << "字节" << endl;

	for (int i = 0; i < R; i++)
	{
		for (int j = 0; j < C; j++)
		{
			res[i][j] = static_cast<Tr>(0);
			for (int k = 0; k < K; k++)
			{
				res[i][j] += static_cast<Tr>(a[i][k] * b[k][j]);
			}
		}
	}
	return;
}

/***************************************************************************
  函数名称：main
  功    能：测试
  输入参数：
  返 回 值：
  说    明：main函数不准更改
***************************************************************************/
int main()
{
	int t1[3][4] = {
		{1,2,3,4},
		{5,6,7,8},
		{9,10,11,12}
	};
	int t2[3][4] = {
		{12,11,10,9},
		{8,7,6,5},
		{4,3,2,1}
	};
	int t3[4][2] = {
		{1, 2},
		{3, 4},
		{5, 6},
		{7, 8}
	};
	int t_add[3][4], t_mul[3][2];

	cout << sp << endl;
	matrix_print("加法运算，源矩阵1：", t1);
	matrix_print("加法运算，源矩阵2：", t2);
	matrix_addition(t_add, t1, t2);	//将t1和t2的和放入t_add中，人工保证三个矩阵行列一致
	matrix_print("加法运算，和矩阵 ：", t_add);
	cout << sp << endl;
	matrix_print("乘法运算，源矩阵1：", t1);
	matrix_print("乘法运算，源矩阵2：", t3);
	matrix_multiplication(t_mul, t1, t3);	//将t1和t2的和放入t_add中，人工保证三个矩阵行列一致
	matrix_print("乘法运算，积矩阵 ：", t_mul);
	cout << sp << endl;

	double d1[2][4] = {
		{1.1, 2.2, 3.3, 4.4},
		{5.5 ,6.6, 7.7, 8.8}
	};
	double d2[2][4] = {
		{8.8, 7.7, 6.6, 5.5},
		{4.4, 3.3, 2.2, 1.1}
	};
	double d_add[2][4];
	/* 不要问为什么矩阵乘法数据类型不同，故意的 */
	float f3[4][3] = {
		{12.12f, 11.11f, 10.10f},
		{9.9f, 8.8f, 7.7f},
		{6.6f, 5.5f, 4.4f},
		{3.3f, 2.2f, 1.1f}
	};
	int i_mul[2][3];

	matrix_print("加法运算，源矩阵1：", d1);
	matrix_print("加法运算，源矩阵2：", d2);
	matrix_addition(d_add, d1, d2);	//将d1和d2的和放入d_add中，人工保证三个矩阵行列一致
	matrix_print("加法运算，和矩阵 ：", d_add);
	cout << sp << endl;
	matrix_print("乘法运算，源矩阵1：", d1);
	matrix_print("乘法运算，源矩阵2：", f3);
	matrix_multiplication(i_mul, d1, f3);	//将t1和t2的和放入t_add中，人工保证三个矩阵行列一致
	matrix_print("乘法运算，积矩阵 ：", i_mul);
	cout << sp << endl;

	return 0;
}
