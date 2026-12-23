#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
 const double Pi = 3.14159;
int main() 
{   
    int a, b, c;
    printf("请输入三角形的两边及其夹角(角度)\n");
    scanf_s("%d %d %d", &a, &b, &c);
    float d = (float)(c * Pi / 180.0); 
    float s = 0.5f * (float)a * (float)b * sinf(d); 
    printf("三角形面积为 : %.3f\n", s);
    return 0;
}