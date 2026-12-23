#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    int *no;
    char *name;
    int *score;
    struct student *next;
};

int main(void)
{
    FILE *fp;
    struct student *head = NULL, *tail = NULL, *p, *q;
    int tno, tscore;
    char tname[17];

    fp = fopen("list.txt", "r");
    if (fp == NULL)
        return -1;

    while (1) {
        if (fscanf(fp, "%d %s %d", &tno, tname, &tscore) != 3)
            break;
        if (tno == 9999999)
            break;

        p = (struct student *)malloc(sizeof(struct student));
        if (p == NULL)
            return -1;
        p->no = (int *)malloc(sizeof(int));
        if (p->no == NULL)
            return -1;
        p->score = (int *)malloc(sizeof(int));
        if (p->score == NULL)
            return -1;
        p->name = (char *)malloc((strlen(tname) + 1) * sizeof(char));
        if (p->name == NULL)
            return -1;

        *p->no = tno;
        *p->score = tscore;
        strcpy(p->name, tname);
        p->next = NULL;

        if (head == NULL)
            head = p;
        else
            tail->next = p;
        tail = p;
    }
    fclose(fp);

    p = head;
    while (p != NULL) {
        printf("%d %s %d\n", *p->no, p->name, *p->score);
        p = p->next;
    }

    p = head;
    while (p != NULL) {
        q = p->next;
        free(p->name);
        free(p->no);
        free(p->score);
        free(p);
        p = q;
    }

    return 0;
}
