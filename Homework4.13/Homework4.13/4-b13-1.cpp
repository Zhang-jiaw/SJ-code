#include <iostream>
#include <iomanip>  
using namespace std;
void hanoi(int n, char src, char aux, char dest) {
    static int step = 0;
    if (n == 1) {
        step++;
        cout << setw(5) << step << ": ";
        if (n < 10)
            cout << n << "#  " << src << "-->" << dest << endl;
        else
            cout << n << "# " << src << "-->" << dest << endl;
        return;
    }
    hanoi(n - 1, src, dest, aux);
    step++;
    cout << setw(5) << step << ": ";
    if (n < 10)
        cout << n << "#  " << src << "-->" << dest << endl;
    else
        cout << n << "# " << src << "-->" << dest << endl;
    hanoi(n - 1, aux, src, dest);
}
int main() {
    int n;
    char start, target;
    cout << "请输入汉诺塔的层数(1-16)" << endl;
    cin >> n;
    cout << "请输入起始柱(A-C)" << endl;
    cin >> start;
    start = toupper(start);
    cout << "请输入目标柱(A-C)" << endl;
    cin >> target;
    target = toupper(target);
    char aux;
    for (aux = 'A'; aux <= 'C'; aux++) {
        if (aux != start && aux != target) break;
    }
    cout << "移动步骤为：" << endl;
    hanoi(n, start, aux, target);
    return 0;
}