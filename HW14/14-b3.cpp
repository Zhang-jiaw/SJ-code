#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>
using namespace std;

int usage(const char *procname)
{
    cout << "Usage: " << procname << " 要检查的学号/all 匹配学号/all 源程序名/all 相似度阀值(60-100) 输出(filename/screen)" << endl << endl;
    cout << "e.g. : " << procname << " 2559999 2559998 all       80 screen" << endl;
    cout << "       " << procname << " 2559999 all     14-b1.cpp 75 result.txt" << endl;
    cout << "       " << procname << " all     all     14-b2.cpp 80 check.dat" << endl;
    cout << "       " << procname << " all     all     all       85 screen" << endl;
    return 0;
}

static bool allDigits(const char *s)
{
    if (s == NULL || *s == '\0')
        return false;
    for (const char *p = s; *p; p++)
        if (!isdigit((unsigned char)*p))
            return false;
    return true;
}

int main(int argc, char *argv[])
{
    if (argc < 6)
    {
        usage(argv[0]);
        return 0;
    }

    const char *checkId = argv[1];
    const char *matchId = argv[2];
    const char *srcFile = argv[3];
    const char *outFile = argv[5];
    int threshold = 80;

    bool checkAll = (strcmp(checkId, "all") == 0);
    bool matchAll = (strcmp(matchId, "all") == 0);

    if (!checkAll)
    {
        if (!allDigits(checkId))
        {
            cout << "要检查的学号不是7位数字" << endl;
            return 0;
        }
        if (strlen(checkId) != 7)
        {
            cout << "要检查的学号不是7位" << endl;
            return 0;
        }
    }

    if (!matchAll)
    {
        if (!allDigits(matchId))
        {
            cout << "要匹配的学号不是7位数字" << endl;
            return 0;
        }
        if (strlen(matchId) != 7)
        {
            cout << "要匹配的学号不是7位" << endl;
            return 0;
        }
    }

    if (checkAll && !matchAll)
    {
        cout << "检查学号是all，匹配学号必须是all" << endl;
        return 0;
    }

    if (strlen(srcFile) > 32)
    {
        cout << "源程序文件名超过了32字节" << endl;
        return 0;
    }

    if (strlen(outFile) > 32)
    {
        cout << "输出结果文件名超过了32字节" << endl;
        return 0;
    }

    threshold = atoi(argv[4]);
    if (threshold < 60 || threshold > 100)
        threshold = 80;

    cout << "参数检查通过" << endl;
    cout << "检查学号：" << checkId << endl;
    cout << "匹配学号：" << matchId << endl;
    cout << "源文件名：" << srcFile << endl;
    cout << "匹配阈值：" << threshold << endl;
    cout << "输出目标：" << outFile << endl;

    return 0;
}