#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int main()
{
    int scores[1000];
    int count[101] = { 0 };
    int n = 0;
    int score;
    int i;
    int ret; 
    printf("请输入成绩（最多1000个），负数结束输入\n");
    while (n < 1000)
    {
        ret = scanf("%d", &score);
        if (ret != 1)
            break;
        if (score < 0)
            break;
        if (score >= 0 && score <= 100)
        {
            scores[n] = score;
            n++;
            count[score]++;
        }
    }
    if (n == 0)
    {
        printf("无有效输入\n");
        return 0;
    }
    printf("输入的数组为：\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", scores[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    if (n % 10 != 0)
        printf("\n");
    printf("分数与人数的对应关系为：\n");
    for (i = 100; i >= 0; i--)
    {
        if (count[i] > 0)
        {
            printf("%d %d\n", i, count[i]);
        }
    }
    return 0;
}