#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define N 10
#define PASS 60
void input(char id[][8], char name[][9], int score[], int n) 
{
    int i;
    for (i = 0; i < n; i++) 
    {
        printf("请输入第%d个人的学号、姓名、成绩\n", i + 1);
        int ret = scanf("%s %s %d", id[i], name[i], &score[i]);
        (void)ret;
    }
}
void sortIdDesc(char id[][8], char name[][9], int score[], int n)
{
    int i, j;
    char tempId[8], tempName[9];
    int tempScore;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (strcmp(id[j], id[j + 1]) < 0) 
            {
                strcpy(tempId, id[j]);
                strcpy(tempName, name[j]);
                tempScore = score[j];
                strcpy(id[j], id[j + 1]);
                strcpy(name[j], name[j + 1]);
                score[j] = score[j + 1];
                strcpy(id[j + 1], tempId);
                strcpy(id[j + 1], tempName);
                score[j + 1] = tempScore;
            }
        }
    }
}
void printPass(char id[][8], char name[][9], int score[], int n)
{
    int i;
    printf("\n及格名单(学号降序):\n");
    for (i = 0; i < n; i++) 
    {
        if (score[i] >= PASS) 
        {
            printf("%s %s %d\n", id[i], name[i], score[i]);
        }
    }
}
int main() 
{
    char id[N][8];
    char name[N][9];
    int score[N];
    input(id, name, score, N);
    sortIdDesc(id, name, score, N);
    printPass(id, name, score, N);
    return 0;
}