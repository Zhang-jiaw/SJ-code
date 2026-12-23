#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <new>
using namespace std;

struct student {
    int no;
    char name[17];
    int score;
    int rank;
};

static void swapStudent(student *a, student *b)
{
    student t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    ifstream in("student.txt");
    student *st;
    int n, i, j;

    if (!in)
        return -1;
    in >> n;

    st = new(nothrow) student[n];
    if (st == NULL) {
        in.close();
        return -1;
    }

    for (i = 0; i < n; i++)
        in >> st[i].no >> st[i].name >> st[i].score;
    in.close();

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
        cout << st[i].no << " " << st[i].name << " "
             << st[i].score << " " << st[i].rank << endl;

    delete[] st;
    return 0;
}
