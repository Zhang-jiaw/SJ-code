#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <new>
using namespace std;

struct person {
    char no[17];
    char name[17];
    char school[33];
};

static void swapPerson(person *a, person *b)
{
    person t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    ifstream in("stulist.txt");
    ofstream out("result.txt");
    person *list;
    int n, m, i;

    if (!in || !out)
        return -1;

    in >> n >> m;
    list = new(nothrow) person[m];
    if (list == NULL) {
        in.close();
        out.close();
        return -1;
    }

    for (i = 0; i < m; i++)
        in >> list[i].no >> list[i].name >> list[i].school;
    in.close();

    srand((unsigned)time(NULL));
    for (i = m - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swapPerson(&list[i], &list[j]);
    }

    for (i = 0; i < n; i++)
        out << list[i].no << " " << list[i].name << " " << list[i].school << endl;
    out.close();

    cout << "已从 " << m << " 人中随机抽取 " << n << " 人，结果见 result.txt" << endl;

    delete[] list;
    return 0;
}

/*
 * 选择理由：采用连续动态空间（数组）而非链表。
 * 随机抽取需要反复按随机下标访问并交换元素，数组支持 O(1) 随机访问，
 * Fisher-Yates 洗牌只需在数组内交换即可完成不重复抽取；链表按下标访问需
 * 从头遍历，定位与交换结点代价高且实现复杂。数组按需申请 m 个结构体，
 * 不分配多余空间。
 */
