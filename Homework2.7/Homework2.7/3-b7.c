#include <stdio.h>
int main()
{
    int a = 5000, b = 2000, c = 1000, d = 500, e = 100, f = 50, g = 10, h = 5, i = 2, j = 1;
    int n1 = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0, n7 = 0, n8 = 0, n9 = 0, n10 = 0;
    float money;
    int money1;
    int total = 0; 
    printf("请输入找零值：\n");
    scanf_s("%f", &money); 
    printf("%.2f\n", money); 
    money1 = (int)(money * 100 + 0.5);
    int y = money1;
    n1 = y / a;    
    y %= a;
    n2 = y / b;    
    y %= b;
    n3 = y / c;    
    y %= c;
    n4 = y / d;    
    y %= d;
    n5 = y / e;    
    y %= e;
    n6 = y / f;   
    y %= f;
    n7 = y / g;    
    y %= g;
    n8 = y / h;    
    y %= h;
    n9 = y / i;    
    y %= i;
    n10 = y / j;   
    total = n1 + n2 + n3 + n4 + n5 + n6 + n7 + n8 + n9 + n10;
    printf("共%d张找零，具体如下：\n", total);
    if (n1 > 0) 
        printf("%-4s：%d张\n", "50元", n1);
    if (n2 > 0) 
        printf("%-4s：%d张\n", "20元", n2);
    if (n3 > 0) 
        printf("%-4s：%d张\n", "10元", n3);
    if (n4 > 0) 
        printf("%-4s：%d张\n", "5元", n4);
    if (n5 > 0) 
        printf("%-4s：%d张\n", "1元", n5);
    if (n6 > 0) 
        printf("%-4s：%d张\n", "5角", n6);
    if (n7 > 0) 
        printf("%-4s：%d张\n", "1角", n7);
    if (n8 > 0) 
        printf("%-4s：%d张\n", "5分", n8);
    if (n9 > 0) 
        printf("%-4s：%d张\n", "2分", n9);
    if (n10 > 0)
        printf("%-4s：%d张\n", "1分", n10);
    return 0;
}