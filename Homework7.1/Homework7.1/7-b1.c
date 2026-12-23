#define _CRT_SECURE_NO_WARNINGS   
#include <stdio.h>
typedef struct 
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeInfo;
int is_leap(int year) 
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
const int days_in_month[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
void tj_time_convert(long long seconds, TimeInfo* t) 
{
    const long long SEC_PER_DAY = 86400LL;
    const long long SEC_PER_HOUR = 3600LL;
    const long long SEC_PER_MIN = 60LL;
    seconds += 8LL * SEC_PER_HOUR;
    t->second = seconds % SEC_PER_MIN;
    long long rem = seconds / SEC_PER_MIN;
    t->minute = rem % 60;
    rem /= 60;
    t->hour = rem % 24;
    long long total_days = rem / 24;
    int year = 1970;
    while (1) 
    {
        long long y_days = is_leap(year) ? 366LL : 365LL;
        if (total_days < y_days) 
            break;
        total_days -= y_days;
        year++;
    }
    t->year = year;
    int month = 1;
    while (1) 
    {
        int md = days_in_month[month - 1];
        if (month == 2 && is_leap(year)) md = 29;
        if (total_days < md) 
            break;
        total_days -= md;
        month++;
    }
    t->month = month;
    t->day = (int)total_days + 1;
}
int main()
{
    long long sec;
    while (scanf("%lld", &sec) == 1 && sec >= 0) 
    {
        TimeInfo t;
        tj_time_convert(sec, &t);
        printf("自定义转换结果：%04d-%02d-%02d %02d:%02d:%02d\n",
            t.year, t.month, t.day, t.hour, t.minute, t.second);
    }
    return 0;
}
