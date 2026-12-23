#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <Windows.h>
#include "5-b7.h"
using namespace std;
static int g_delay = 500;       
static bool g_showState = true; 
int A[10], B[10], C[10];
int topA = 0, topB = 0, topC = 0;
void initHanoi(int n) {
    topA = n;
    for (int i = 0; i < n; i++) {
        A[i] = n - i;
    }
    topB = topC = 0;
}
void showState(int n) {
    if (!g_showState) return;
    cct_gotoxy(1, 1);
    cout << "A柱: ";
    for (int i = 0; i < topA; i++) cout << A[i] << " ";
    cout << endl;
    cout << "B柱: ";
    for (int i = 0; i < topB; i++) cout << B[i] << " ";
    cout << endl;
    cout << "C柱: ";
    for (int i = 0; i < topC; i++) cout << C[i] << " ";
    cout << endl;
    Sleep(g_delay); 
}
void moveDisk(int src[], int& topSrc, int dest[], int& topDest, int n) {
    int disk = src[--topSrc];
    dest[topDest++] = disk;
    showState(n);
}
void hanoi(int n, int src[], int& topSrc, int dest[], int& topDest, int temp[], int& topTemp) {
    if (n == 1) {
        moveDisk(src, topSrc, dest, topDest, n);
        return;
    }
    hanoi(n - 1, src, topSrc, temp, topTemp, dest, topDest);
    moveDisk(src, topSrc, dest, topDest, n);
    hanoi(n - 1, temp, topTemp, dest, topDest, src, topSrc);
}
int main() {
    int n; 
    cout << "请输入圆盘数量（1-10）：";
    cin >> n;
    if (n < 1 || n > 10) {
        cout << "圆盘数量需在1-10之间！" << endl;
        system("pause");
        return 1;
    }
    cout << "请输入延时档位（0-4，对应0ms/50ms/200ms/500ms/1000ms）：";
    int delayOpt;
    cin >> delayOpt;
    switch (delayOpt) {
    case 0: g_delay = 0; break;
    case 1: g_delay = 50; break;
    case 2: g_delay = 200; break;
    case 3: g_delay = 500; break;
    case 4: g_delay = 1000; break;
    default: g_delay = 500;
    }
    initHanoi(n);
    showState(n);
    hanoi(n, A, topA, C, topC, B, topB);
    cout << "\n移动完成！" << endl;
    system("pause");
    return 0;
}