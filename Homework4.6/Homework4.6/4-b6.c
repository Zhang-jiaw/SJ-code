#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int GCD(int m, int n)
{
    return n == 0 ? m : GCD(n, m % n);
}
int LCM(int m, int n)
{
    return m / GCD(m, n) * n;
}
int main()
{
    int m, n;
    printf("请输入两个正整数\n");
    if (scanf("%d %d", &m, &n) != 2 || m <= 0 || n <= 0)
    {
        printf("输入错误，请输入两个正整数！\n");
        return 1;
    }
    printf("最大公约数：%d\n", GCD(m, n));
    printf("最小公倍数：%d\n", LCM(m, n));
    return 0;
}