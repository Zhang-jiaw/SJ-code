#include <iostream>
#include <iomanip>
using namespace std;
int tower[3][10];   
int top[3];         
int step = 0;      
void printS()
{
    cout << "A:";
    for (int i = top[0]; i >= 0; --i)
    {
        cout << " " << tower[0][i];
    }
    for (int i = top[0] + 1; i < 10; ++i)
    {
        cout << "  ";
    }
    cout << "    ";
    cout << "B:";
    for (int i = top[1]; i >= 0; --i)
    {
        cout << " " << tower[1][i];
    }
    for (int i = top[1] + 1; i < 10; ++i)
    {
        cout << "  ";
    }
    cout << "    ";
    cout << "C:";
    for (int i = top[2]; i >= 0; --i)
    {
        cout << " " << tower[2][i];
    }
    cout << endl;
}
void moveD(int from, int to)
{
    int disk = tower[from][top[from]];
    top[from]--;
    top[to]++;
    tower[to][top[to]] = disk;
    step++;
    cout << "第" << setw(4) << step << "步(" << setw(2) << disk << "): " << (char)('A' + from) << "-->" << (char)('A' + to) << " ";
    printS();
}
void hanoi(int n, int from, int aux, int to)
{
    if (n == 1)
    {
        moveD(from, to);
        return;
    }
    hanoi(n - 1, from, to, aux);
    moveD(from, to);
    hanoi(n - 1, aux, from, to);
}
int main()
{
    int n;
    char start, target;
    int from, to, aux;
    cout << "请输入汉诺塔的层数(1-10):\n";
    cin >> n;
    if (n < 1 || n > 10)
    {
        cout << "层数超出范围！\n";
        return 0;
    }
    cout << "请输入起始柱(A-C):\n";
    cin >> start;
    cout << "请输入目标柱(A-C):\n";
    cin >> target;
    from = start - 'A';
    to = target - 'A';
    aux = 3 - from - to;
    for (int i = 0; i < 3; ++i)
        top[i] = -1;
    for (int i = n; i >= 1; --i)
    {
        top[from]++;
        tower[from][top[from]] = i;
    
    cout << "初始: ";
    printS();
    hanoi(n, from, aux, to);
    return 0;
}