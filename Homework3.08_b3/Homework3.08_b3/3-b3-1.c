#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
int main()
{
    double a , b , c , d , e;
    printf("请输入[0,100亿)之间的数字：\n");
    scanf_s("%lf", &a);
    a += 1e-5;
    b = a / 10;
    printf("%-1s : %d\n", "十亿位", (int)(b) / 100000000);
    printf("%-1s : %d\n", "亿位  ", (int)(b) % 100000000 / 10000000);
    printf("%-1s : %d\n", "千万位", (int)(b) % 10000000 / 1000000);
    printf("%-1s : %d\n", "百万位", (int)(b) % 1000000 / 100000);
    printf("%-1s : %d\n", "十万位", (int)(b) % 100000 / 10000);
    printf("%-1s : %d\n", "万位  ", (int)(b) % 10000 / 1000);
    printf("%-1s : %d\n", "千位  ", (int)(b) % 1000 / 100);
    printf("%-1s : %d\n", "百位  ", (int)(b) % 100 /10);
    printf("%-1s : %d\n", "十位  ", (int)(b) % 10 );
    c =(b - (int)(b))*10;
    printf("%-1s : %d\n", "个位  ", (int)(c));
    d = (c - (int)(c)) * 10;
    printf("%-1s : %d\n", "角    ", (int)(d));
    e = (d - (int)(d)) * 10;
    printf("%-1s : %d\n", "分    ", (int)(e));
    return 0;
}