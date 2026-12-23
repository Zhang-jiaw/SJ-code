#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <ctype.h>
int step = 0;
void hanoi(int n, char src, char aux, char dest) {
    if (n == 1) {
        printf("%5d: ", ++step);
        if (n < 10) {
            printf("%d#  %c-->%c\n", n, src, dest);
        }
        else {
            printf("%d# %c-->%c\n", n, src, dest);
        }
        return;
    }
    hanoi(n - 1, src, dest, aux);
    printf("%5d: ", ++step);
    if (n < 10) {
        printf("%d#  %c-->%c\n", n, src, dest);
    }
    else {
        printf("%d# %c-->%c\n", n, src, dest);
    }

    hanoi(n - 1, aux, src, dest);
}
int main() {
    int n;
    char start, target;
    char c;
    while (1) {
        printf("请输入汉诺塔的层数(1-16)\n");
        if (scanf("%d", &n) == 1 && n >= 1 && n <= 16) {
            break;
        }
        else {
            printf("层数输入无效，请重新输入(1-16)\n");
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
    while ((c = getchar()) != '\n' && c != EOF);
    while (1) {
        printf("请输入起始柱(A-C)\n");
        if (scanf("%c", &start) == 1) {
            start = toupper(start);
            if (start >= 'A' && start <= 'C') {
                break;
            }
        }
        while ((c = getchar()) != '\n' && c != EOF);
    }
    while ((c = getchar()) != '\n' && c != EOF);
    while (1) {
        printf("请输入目标柱(A-C)\n");
        if (scanf("%c", &target) == 1) {
            target = toupper(target);
            if (target >= 'A' && target <= 'C' && target != start) {
                break;
            }
            else {
                printf("目标柱无效，请重新输入(A-C，且不能与起始柱相同)\n");
            }
        }
        while ((c = getchar()) != '\n' && c != EOF);
    }
    char aux;
    for (aux = 'A'; aux <= 'C'; aux++) {
        if (aux != start && aux != target) {
            break;
        }
    }
    printf("移动步骤为：\n");
    hanoi(n, start, aux, target);
    return 0;
}