#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main() {
    int year, month, week;
    int ny = 0;  
    while (!ny) {
        printf("请输入年份(2000-2030)和月份(1-12)：");
        if (scanf("%d %d", &year, &month) == 2) {
            if (year >= 2000 && year <= 2030 && month >= 1 && month <= 12) {
                ny = 1;
            }
            else {
                printf("输入非法,请重新输入\n\n");
            }
        }
        else {
            fflush(stdin);  
            printf("输入非法,请重新输入\n\n");
        }
    }
    ny = 0;
    while (!ny) {
        printf("请输入%d年%d月1日的星期(0-6表示星期日-星期六)：", year, month);
        if (scanf("%d", &week) == 1 && week >= 0 && week <= 6) {
            ny = 1;
        }
        else {
            fflush(stdin);
            printf("输入非法,请重新输入\n\n");
        }
    }
    int days;
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
        days = 31;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11) {
        days = 30;
    }
    else {
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            days = 29;
        }
        else {
            days = 28;
        }
    }
    printf("\n%d年%d月的月历为：\n\n", year, month);
    printf("星期日  星期一  星期二  星期三  星期四  星期五  星期六\n");
    for (int i = 0; i < week; i++) {
        printf("%8s", "");
    }
    int p = week;
    for (int day = 1; day <= days; day++) {
        printf("%-8d", day);  
        p++;
        if (p % 7 == 0) {
            printf("\n");
        }
    }
    if (p % 7 != 0) {
        printf("\n");
    }
    return 0;
}