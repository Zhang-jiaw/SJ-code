#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
int getDaysOfMonth(int year, int month) {
    if (month == 1) return 31;
    if (month == 2) {
        if (isLeapYear(year)) return 29;
        else return 28;
    }
    if (month == 3) return 31;
    if (month == 4) return 30;
    if (month == 5) return 31;
    if (month == 6) return 30;
    if (month == 7) return 31;
    if (month == 8) return 31;
    if (month == 9) return 30;
    if (month == 10) return 31;
    if (month == 11) return 30;
    if (month == 12) return 31;
    return 0;
}
int zeller(int year, int month) {
    if (month < 3) {
        month += 12;
        year--;
    }
    int c = year / 100;
    int y = year % 100;
    int d = 1;
    int w = (y + y / 4 + c / 4 - 2 * c + 26 * (month + 1) / 10 + d - 1) % 7;
    if (w < 0) w += 7;
    return w;
}
void calendar(int year, int month) {
    printf("%d年%d月\n", year, month);
    printf("======================================================\n");
    printf("星期日  星期一  星期二  星期三  星期四  星期五  星期六\n");
    printf("======================================================\n");
    int firstDay = zeller(year, month);
    int totalDays = getDaysOfMonth(year, month);
    for (int i = 0; i < firstDay; i++) {
        printf("       ");
    }
    for (int day = 1; day <= totalDays; day++) {
        printf("%7d", day); 
        if ((day + firstDay) % 7 == 0) {
            printf("\n");
        }
    }
    printf("\n======================================================\n");
}
int main() {
    int year, month;
    while (1) {
        printf("请输入年[1900-2100]、月\n");
        if (scanf("%d %d", &year, &month) != 2) {
            while (getchar() != '\n');
            printf("输入错误，请重新输入！\n");
            continue;
        }
        if (year < 1900 || year > 2100) {
            printf("年份错误，请重新输入！\n");
            continue;
        }
        if (month < 1 || month > 12) {
            printf("月份错误，请重新输入！\n");
            continue;
        }
        printf("\n");
        calendar(year, month);
        break;
    }
    return 0;
}