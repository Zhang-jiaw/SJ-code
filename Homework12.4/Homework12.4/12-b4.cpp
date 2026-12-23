#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

static int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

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
    cerr << "  a.hex                     : 不带路径形式" << endl;
    cerr << "  ..\\data\\b.txt            : 相对路径形式" << endl;
    cerr << "  C:\\Windows\\System32\\c.hex : 绝对路径形式" << endl;
    cerr << "请输入要转换的hex格式文件名 : ";

    char hexName[1024];
    char outName[1024];
    cin.getline(hexName, sizeof(hexName));
    cleanName(hexName);

    cerr << "请输入转换后的文件名" << endl << ": ";
    cin.getline(outName, sizeof(outName));
    cleanName(outName);

    ifstream fin(hexName, ios::in | ios::binary);
    if (!fin) {
        cerr << "打开失败!" << endl;
        return 0;
    }

    ofstream fout(outName, ios::out | ios::binary | ios::trunc);
    if (!fout) {
        cerr << "创建失败!" << endl;
        fin.close();
        return 0;
    }

    char line[1024];
    bool first = true;

    while (fin.getline(line, sizeof(line))) {
        int len = static_cast<int>(strlen(line));
        if (len > 0 && line[len - 1] == '\r') {
            line[len - 1] = '\0';
            len--;
        }

        int start = 0;
        if (first) {
            if (len >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                start = 3;
            }
            first = false;
        }

        for (int i = 0; i < 16; i++) {
            int pos;
            if (i <= 7) {
                pos = 11 + 3 * i;
            } else {
                pos = 13 + 3 * i;
            }
            pos += start;

            if (pos + 1 >= len) break;

            int h1 = hexValue(line[pos]);
            int h2 = hexValue(line[pos + 1]);
            if (h1 < 0 || h2 < 0) break;

            unsigned char b = static_cast<unsigned char>((h1 << 4) | h2);
            fout.put(static_cast<char>(b));
        }
    }

    fin.close();
    fout.close();
    return 0;
}
