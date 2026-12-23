#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <new>
using namespace std;

static int readAll(const char *name, char *&buf, long &len)
{
    ifstream in(name, ios::binary);
    long n;

    if (!in)
        return -1;
    in.seekg(0, ios::end);
    n = (long)in.tellg();
    if (n < 0) { in.close(); return -2; }
    in.seekg(0, ios::beg);

    buf = new(nothrow) char[n > 0 ? n : 1];
    if (buf == NULL) { in.close(); return -2; }
    if (n > 0)
        in.read(buf, n);
    in.close();
    len = n;
    return 0;
}

static int detect(const char *buf, long len, int &crlfCount, int &lfCount)
{
    long i;
    int hasCrlf = 0, hasLf = 0;
    crlfCount = 0;
    lfCount = 0;

    for (i = 0; i < len; i++) {
        if ((unsigned char)buf[i] == 0x0A) {
            if (i > 0 && (unsigned char)buf[i - 1] == 0x0D) {
                hasCrlf = 1;
                crlfCount++;
            } else {
                hasLf = 1;
                lfCount++;
            }
        }
    }
    if (hasCrlf && hasLf)
        return 0;
    if (hasCrlf)
        return 1;
    if (hasLf)
        return 2;
    return 0;
}

int main(int argc, char *argv[])
{
    char *buf = NULL;
    long len = 0;
    int crlfCount, lfCount, type;

    if (argc < 2)
        return 0;

    if (strcmp(argv[1], "--check") == 0) {
        int r;
        if (argc != 3)
            return 0;
        r = readAll(argv[2], buf, len);
        if (r == -1 || r == -2) {
            cout << "文件打开失败" << endl;
            return 0;
        }
        type = detect(buf, len, crlfCount, lfCount);
        delete[] buf;
        if (type == 1)
            cout << "Windows格式" << endl;
        else if (type == 2)
            cout << "Linux格式" << endl;
        else
            cout << "文件格式无法识别" << endl;
    } else if (strcmp(argv[1], "--convert") == 0) {
        int r;
        ofstream out;
        long i;
        int changed = 0;

        if (argc != 5)
            return 0;
        r = readAll(argv[3], buf, len);
        if (r == -1 || r == -2) {
            cout << "文件打开失败" << endl;
            return 0;
        }
        type = detect(buf, len, crlfCount, lfCount);

        if (strcmp(argv[2], "wtol") == 0) {
            if (type != 1) {
                cout << "文件格式无法识别" << endl;
                delete[] buf;
                return 0;
            }
            out.open(argv[4], ios::binary);
            if (!out) {
                cout << "文件打开失败" << endl;
                delete[] buf;
                return 0;
            }
            for (i = 0; i < len; i++) {
                if ((unsigned char)buf[i] == 0x0D && i + 1 < len &&
                    (unsigned char)buf[i + 1] == 0x0A) {
                    out.put(0x0A);
                    i++;
                    changed++;
                } else {
                    out.put(buf[i]);
                }
            }
            out.close();
            cout << "转换完成，去除" << changed << "个0x0D" << endl;
        } else if (strcmp(argv[2], "ltow") == 0) {
            if (type != 2) {
                cout << "文件格式无法识别" << endl;
                delete[] buf;
                return 0;
            }
            out.open(argv[4], ios::binary);
            if (!out) {
                cout << "文件打开失败" << endl;
                delete[] buf;
                return 0;
            }
            for (i = 0; i < len; i++) {
                if ((unsigned char)buf[i] == 0x0A) {
                    out.put(0x0D);
                    out.put(0x0A);
                    changed++;
                } else {
                    out.put(buf[i]);
                }
            }
            out.close();
            cout << "转换完成，加入" << changed << "个0x0D" << endl;
        }
        delete[] buf;
    }

    return 0;
}
