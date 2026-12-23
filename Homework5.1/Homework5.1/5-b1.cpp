#include <iostream>
using namespace std;
int main()
{
    const int MAX = 20;
    int a[MAX];
    int size = 0;
    int num;
    cout << "请输入任意个正整数（升序，最多20个），0或负数结束输入" << endl;
    while (size < MAX)
    {
        cin >> num;
        if (num <= 0)
            break;
        a[size] = num;
        size++;
    }
    while (cin.peek() != '\n' && cin.peek() != EOF)
        cin.ignore();
    if (size == 0)
    {
        cout << "无有效输入" << endl;
        return 0;
    }
    cout << "原数组为：" << endl;
    for (int i = 0; i < size; ++i)
    {
        if (i != 0)
            cout << " ";
        cout << a[i];
    }
    cout << endl;
    cout << "请输入要插入的正整数" << endl;
    int insert;
    cin >> insert;
    int pos = 0;
    while (pos < size && a[pos] < insert)
        pos++;
    for (int i = size; i > pos; --i)
    {
        a[i] = a[i - 1];
    }
    a[pos] = insert;
    size++;
    cout << "插入后的数组为：" << endl;
    for (int i = 0; i < size; ++i)
    {
        if (i != 0)
            cout << " ";
        cout << a[i];
    }
    cout << endl;
    return 0;
}