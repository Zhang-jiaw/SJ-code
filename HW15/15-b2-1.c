#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct student {
    int no;
    char name[17];
    int score;
    struct student *next;
};

int main(void)
{
    FILE *fp;
    struct student *head = NULL, *tail = NULL, *p, *q;

    fp = fopen("list.txt", "r");
    if (fp == NULL)
        return -1;

    while (1) {
        p = (struct student *)malloc(sizeof(struct student));
        if (p == NULL)
            return -1;
        if (fscanf(fp, "%d %s %d", &p->no, p->name, &p->score) != 3) {
            free(p);
            break;
        }
        if (p->no == 9999999) {
            free(p);
            break;
        }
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
        printf("%d %s %d\n", p->no, p->name, p->score);
        p = p->next;
    }

    p = head;
    while (p != NULL) {
        q = p->next;
        free(p);
        p = q;
    }

    return 0;
}
