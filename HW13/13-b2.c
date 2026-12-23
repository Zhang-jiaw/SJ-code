#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

/***************************************************************************
  函数名称：definite_integration
  功    能：矩形法求定积分的通用函数，矩形取右端点函数值
  输入参数：f 指向被积函数的函数指针；low 积分下限；high 积分上限；
            n 区间划分数量
  返 回 值：定积分近似值
  说    明：函数体内不出现任何选择形式（if/switch/条件表达式）
***************************************************************************/
double definite_integration(double (*f)(double), double low, double high, int n)
{
	double step;
	double sum;
	int i;

	step = (high - low) / n;
	sum = 0;
	for (i = 1; i <= n; i++)
		sum += f(low + i * step) * step;
	return sum;
}

int main()
{
	int n;
	double low, high, value;

	printf("请输入sinxdx的下限、上限及区间划分数量\n");
	scanf("%lf %lf %d", &low, &high, &n);
	value = definite_integration(sin, low, high, n);
	printf("sinxdx[%g~%g/n=%d] : %g\n", low, high, n, value);

	printf("请输入cosxdx的下限、上限及区间划分数量\n");
	scanf("%lf %lf %d", &low, &high, &n);
	value = definite_integration(cos, low, high, n);
	printf("cosxdx[%g~%g/n=%d] : %g\n", low, high, n, value);

	printf("请输入e^xdx的下限、上限及区间划分数量\n");
	scanf("%lf %lf %d", &low, &high, &n);
	value = definite_integration(exp, low, high, n);
	printf("e^xdx[%g~%g/n=%d] : %g\n", low, high, n, value);

	return 0;
}
