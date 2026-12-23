#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

static void cleanName(char* s) {
    int len = static_cast<int>(strlen(s));
    int b = 0;
    int e = len - 1;
    while (b <= e && (s[b] == ' ' || s[b] == '\t')) b++;
    while (e >= b && (s[e] == ' ' || s[e] == '\t')) e--;
    if (b <= e && s[b] == '"' && s[e] == '"') {
        b++;
        e--;
    }
    int n = e - b + 1;
    if (n < 0) n = 0;
    for (int i = 0; i < n; i++) s[i] = s[b + i];
    s[n] = '\0';
}

int main() {
    cerr << "文件名以下形式均可以：" << endl;
    cerr << "  a.txt                     : 不带路径形式" << endl;
    cerr << "  ..\\data\\b.dat            : 相对路径形式" << endl;
    cerr << "  C:\\Windows\\System32\\c.dat : 绝对路径形式" << endl;
    cerr << "请输入文件名 : ";

    char name[1024];
    cin.getline(name, sizeof(name));
    cleanName(name);

    ifstream fin(name, ios::in | ios::binary);
    if (!fin) {
        cerr << "打开失败!" << endl;
        return 0;
    }

    unsigned char buf[16];
    streamoff offset = 0;
    cout << hex << uppercase << setfill('0');

    while (true) {
        fin.read(reinterpret_cast<char*>(buf), 16);
        streamsize n = fin.gcount();
        if (n <= 0) break;

        cout << setw(8) << offset << ':' << "  ";

        for (int i = 0; i < 16; i++) {
            if (i < n) {
                cout << setw(2) << static_cast<int>(buf[i]);
            } else {
                cout << "  ";
            }
            if (i == 7) {
                if (n > 8) {
                    cout << " - ";
                } else {
                    cout << "   ";
                }
            } else if (i != 15) {
                cout << ' ';
            }
        }

        cout << "  ";
        for (int i = 0; i < n; i++) {
            int c = static_cast<int>(buf[i]);
            if (c >= 33 && c <= 126) {
                cout << static_cast<char>(buf[i]);
            } else {
                cout << '.';
            }
        }
        cout << endl;

        offset += n;
    }

    fin.close();
    return 0;
}
