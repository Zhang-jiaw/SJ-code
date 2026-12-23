#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

static void printState(short state, const char *prefix)
{
    printf("%s0x%04X\n", prefix, (unsigned short)state);
    for (int i = 0; i < 9; i++)
        printf("%-4c", 'A' + i);
    printf("%c\n", 'J');
    for (int i = 0; i < 10; i++)
        printf("%-4s", ((state >> i) & 1) ? "ON" : "OFF");
    printf("\n");
    printf("\n");
}

int main()
{
    short state = 0;
    char line[256];

    printState(state, "初始状态：");

    while (true)
    {
        printf("请以(\"A On /J Off\"形式输入，输入\"Q on/off\"退出)\n");
        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        char *p = line;
        while (*p == ' ' || *p == '\t')
            p++;

        char sw = (char)toupper(*p);
        if (sw == 'Q')
            break;

        p++;
        while (*p == ' ' || *p == '\t')
            p++;

        char val[16];
        int vi = 0;
        while (*p && *p != ' ' && *p != '\t' && *p != '\n' && *p != '\r' && vi < 14)
            val[vi++] = (char)toupper(*p++);
        val[vi] = '\0';

        if (sw < 'A' || sw > 'J')
            continue;

        int bit = sw - 'A';
        if (strcmp(val, "ON") == 0)
            state |= (short)(1 << bit);
        else if (strcmp(val, "OFF") == 0)
            state &= (short)~(1 << bit);
        else
            continue;

        printState(state, "当前状态：");
    }

    return 0;
}