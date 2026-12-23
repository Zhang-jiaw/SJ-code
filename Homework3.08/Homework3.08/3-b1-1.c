#include <stdio.h>
const double Pi = 3.14159;
int main()
{
    double r, h;
    printf("请输入半径和高度\n");
    scanf_s("%lf %lf", &r, &h);
    printf("%-12s : %.2f\n", "圆周长", 2 * Pi * r);
    printf("%-12s : %.2f\n", "圆面积", Pi * r * r);
    printf("%-12s : %.2f\n", "圆球表面积", 4 * Pi * r * r);
    printf("%-12s : %.2f\n", "圆球体积", 4.0 / 3.0 * Pi * r * r * r);
    printf("%-12s : %.2f\n", "圆柱体积", Pi * r * r * h);
    return 0;
}