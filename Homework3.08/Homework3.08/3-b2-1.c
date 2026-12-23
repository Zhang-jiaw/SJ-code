#include <stdio.h>
int main()
{
    int a;
    printf("请输入一个[1,30000)的整数:\n");
    scanf_s("%d", &a);
    printf("%-12s : %d\n", "万位", a / 10000);
    printf("%-12s : %d\n", "千位", a % 10000 / 1000);
    printf("%-12s : %d\n", "百位", a % 1000 / 100);
    printf("%-12s : %d\n", "十位", a % 100 / 10);
    printf("%-12s : %d\n", "个位", a % 10);
    return 0;
}