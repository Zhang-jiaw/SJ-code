#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
int topA, topB, topC;
int towerA[10];
int towerB[10];
int towerC[10];
int step = 0;
void printS()
{
    int i;
    printf("A:");
    for (i = topA; i >= 0; --i)
        printf(" %d", towerA[i]);
    for (i = topA + 1; i < 10; ++i)
        printf("  ");
    printf("    ");
    printf("B:");
    for (i = topB; i >= 0; --i)
        printf(" %d", towerB[i]);
    for (i = topB + 1; i < 10; ++i)
        printf("  ");
    printf("    ");

    printf("C:");
    for (i = topC; i >= 0; --i)
        printf(" %d", towerC[i]);
    printf("\n");
}
void moveD(int from, int to)
{
    int disk;
    if (from == 0) 
    { 
        disk = towerA[topA--]; 
    }
    else if (from == 1) 
    { 
        disk = towerB[topB--]; 
    }
    else 
    { 
        disk = towerC[topC--];
    }
    if (to == 0) 
    { 
        towerA[++topA] = disk; 
    }
    else if (to == 1) 
    { 
        towerB[++topB] = disk; 
    }
    else 
    { 
        towerC[++topC] = disk; 
    }

    step++;
    printf("第%4d步(%2d): %c-->%c ", step, disk, 'A' + from, 'A' + to);
    printS();
}
void hanoi(int n, int from, int aux, int to)
{
    if (n == 1) 
    { 
        moveD(from, to); return;
    }
    hanoi(n - 1, from, to, aux);
    moveD(from, to);
    hanoi(n - 1, aux, from, to);
}
int main()
{
    int n, ret;
    char start, target;
    int from, to, aux;
    int i;
    printf("请输入汉诺塔的层数(1-10):\n");
    ret = scanf("%d", &n);
    if (ret != 1 || n < 1 || n > 10) {
        printf("层数超出范围！\n");
        return 0;
    }
    printf("请输入起始柱(A-C):\n");
    ret = scanf(" %c", &start);
    printf("请输入目标柱(A-C):\n");
    ret = scanf(" %c", &target);
    from = start - 'A';
    to = target - 'A';
    aux = 3 - from - to;

    topA = topB = topC = -1;
    if (from == 0) {
        for (i = n; i >= 1; --i) 
            towerA[++topA] = i;
    }
    else if (from == 1) {
        for (i = n; i >= 1; --i) 
            towerB[++topB] = i;
    }
    else {
        for (i = n; i >= 1; --i) 
            towerC[++topC] = i;
    }
    printf("初始: ");
    printS();
    hanoi(n, from, aux, to);
    return 0;
}