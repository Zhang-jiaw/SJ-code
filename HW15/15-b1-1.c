#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct student {
    int no;
    char name[17];
    int score;
    int rank;
};

static void swapStudent(struct student *a, struct student *b)
{
    struct student t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    FILE *fp;
    struct student *st;
    int n, i, j;

    fp = fopen("student.txt", "r");
    if (fp == NULL)
        return -1;
    if (fscanf(fp, "%d", &n) != 1) {
        fclose(fp);
        return -1;
    }

    st = (struct student *)malloc((size_t)n * sizeof(struct student));
    if (st == NULL) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d %s %d", &st[i].no, st[i].name, &st[i].score) != 3) {
            free(st);
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (st[j].score < st[j + 1].score)
                swapStudent(&st[j], &st[j + 1]);
        }
    }

    st[0].rank = 1;
    for (i = 1; i < n; i++) {
        if (st[i].score == st[i - 1].score)
            st[i].rank = st[i - 1].rank;
        else
            st[i].rank = i + 1;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (st[j].no > st[j + 1].no)
                swapStudent(&st[j], &st[j + 1]);
        }
    }

    for (i = 0; i < n; i++)
        printf("%d %s %d %d\n", st[i].no, st[i].name, st[i].score, st[i].rank);

    free(st);
    return 0;
}
