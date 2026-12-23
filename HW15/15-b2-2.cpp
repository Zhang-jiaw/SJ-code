#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <new>
using namespace std;

struct student {
    int no;
    char name[17];
    int score;
    struct student *next;
};

int main(void)
{
    ifstream in("list.txt");
    student *head = NULL, *tail = NULL, *p, *q;

    if (!in)
        return -1;

    while (1) {
        p = new(nothrow) student;
        if (p == NULL)
            return -1;
        if (!(in >> p->no >> p->name >> p->score)) {
            delete p;
            break;
        }
        if (p->no == 9999999) {
            delete p;
            break;
        }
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
        cout << p->no << " " << p->name << " " << p->score << endl;
        p = p->next;
    }

    p = head;
    while (p != NULL) {
        q = p->next;
        delete p;
        p = q;
    }

    return 0;
}
