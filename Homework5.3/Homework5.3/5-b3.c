#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int isLeap(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        return 1;
    else
        return 0;
}
int dayOfYear(int year, int month, int day)
{
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int total = 0;
    int i;
    for (i = 1; i < month; i++)
    {
        total += days[i];
    }
    if (isLeap(year) && month > 2)
    {
        total += 1;
    }
    total += day;
    return total;
}
int main()
{
    int year, month, day;
    int leap;
    int maxDay;
    int ret;
    printf("请输入年 月 日（用空格分隔）：\n");
    ret = scanf("%d %d %d", &year, &month, &day);
    if (ret != 3)
    {
        printf("输入格式非法！\n");
        return 0;
    }
    if (year <= 0 || month < 1 || month > 12 || day < 1)
    {
        printf("输入日期非法！\n");
        return 0;
    }
    leap = isLeap(year);
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    maxDay = days[month];
    if (month == 2 && leap)
    {
        maxDay = 29;
    }
    if (day > maxDay)
    {
        printf("输入日期非法！\n");
        return 0;
    }
    int dayOffYear = dayOfYear(year, month, day);
    printf("%d年%d月%d日是该年的第%d天\n", year, month, day, dayOffYear);
    return 0;
}