#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <new>
using namespace std;

struct student {
    int *no;
    char *name;
    int *score;
    struct student *next;
};

int main(void)
{
    ifstream in("list.txt");
    student *head = NULL, *tail = NULL, *p, *q;
    int tno, tscore;
    char tname[17];

    if (!in)
        return -1;

    while (1) {
        if (!(in >> tno >> tname >> tscore))
            break;
        if (tno == 9999999)
            break;

        p = new(nothrow) student;
        if (p == NULL)
            return -1;
        p->no = new(nothrow) int(tno);
        if (p->no == NULL)
            return -1;
        p->score = new(nothrow) int(tscore);
        if (p->score == NULL)
            return -1;
        p->name = new(nothrow) char[strlen(tname) + 1];
        if (p->name == NULL)
            return -1;
        strcpy(p->name, tname);
        p->next = NULL;

        if (head == NULL)
            head = p;
        else
            tail->next = p;
        tail = p;
    }
    in.close();

    p = head;
    while (p != NULL) {
        cout << *p->no << " " << p->name << " " << *p->score << endl;
        p = p->next;
    }

    p = head;
    while (p != NULL) {
        q = p->next;
        delete[] p->name;
        delete p->no;
        delete p->score;
        delete p;
        p = q;
    }

    return 0;
}
