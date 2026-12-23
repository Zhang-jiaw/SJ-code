#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
void convertUnsigned(unsigned int n) {
    if (n == 0) {
        return;
    }
    unsigned int digit = n % 10;
    printf("%c ", '0' + digit);
    convertUnsigned(n / 10);
}
void convert(int n) {
    int isNegative = 0;
    if (n < 0) {
        isNegative = 1;
        n = -n;
    }
    if (n == 0) {
        return;
    }
    int digit = n % 10;
    printf("%c ", '0' + digit);
    convert(n / 10);
    if (isNegative) {
        printf("-");
    }
}
int main()
{
    int n;
    printf("请输入一个整数\n");
    (void)scanf("%d", &n);
    if (n == 0) {
        printf("0");
    }
    else {
        convert(n);
    }
    printf("\n");
    return 0;
}