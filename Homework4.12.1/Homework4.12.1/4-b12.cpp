#include <iostream>
#include <cstdio>
#include <cctype>
using namespace std;
int step_cnt = 0;
void hanoi(int n, char src, char aux, char dest) {
    if (n == 1) {
        printf("%2d# %c-->%c\n", ++step_cnt, src, dest);
        return;
    }
    hanoi(n - 1, src, dest, aux);
    printf("%2d# %c-->%c\n", ++step_cnt, src, dest);
    hanoi(n - 1, aux, src, dest);
}
int main() {
    int n;          
    char start, target; 
    char c;         
    while (true) {
        cout << "请输入汉诺塔的层数(1-16)" << endl;
        if (cin >> n && n >= 1 && n <= 16) {
            break; 
        }
        else {
            cout << "层数输入无效，请重新输入(1-16)" << endl;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
    while ((c = getchar()) != '\n' && c != EOF);
    while (true) {
        cout << "请输入起始柱(A~C)" << endl;
        if (cin >> start) {
            start = toupper(start); 
            if (start >= 'A' && start <= 'C') {
                break; 
            }
            else {
                cout << "起始柱输入无效，请重新输入(A~C)" << endl;
            }
        }
        while ((c = getchar()) != '\n' && c != EOF);
    }
    while ((c = getchar()) != '\n' && c != EOF);
    while (true) {
        cout << "请输入目标柱(A~C)" << endl;
        if (cin >> target) {
            target = toupper(target); 
            if (target >= 'A' && target <= 'C' && target != start) {
                break; 
            }
            else if (target == start) {
                cout << "目标柱不能与起始柱相同，请重新输入(A~C)" << endl;
            }
            else {
                cout << "目标柱输入无效，请重新输入(A~C)" << endl;
            }
        }
        while ((c = getchar()) != '\n' && c != EOF);
    }
    while ((c = getchar()) != '\n' && c != EOF);
        char aux;
    if ((start == 'A' && target == 'B') || (start == 'B' && target == 'A')) 
        aux = 'C';
    else if ((start == 'A' && target == 'C') || (start == 'C' && target == 'A'))
        aux = 'B';
    else 
        aux = 'A'; 
    cout << "移动步骤为:" << endl;
    step_cnt = 0; 
    hanoi(n, start, aux, target);
    return 0;
}