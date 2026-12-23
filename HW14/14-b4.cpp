#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>
using namespace std;

struct OptDef
{
    const char *name;
    const char *desc;
    int hasArg;
    int minVal;
    int maxVal;
    int defVal;
    int value;
};

static OptDef opts[] = {
    { "-l", "大小", 1, 32,   64000, 64, 0 },
    { "-n", "数量", 1, 1,    1024,  4,  0 },
    { "-t", "",     0, 0,    1,     0,  0 }
};
#define OPT_COUNT (sizeof(opts) / sizeof(opts[0]))

static void printUsage(const char *proc)
{
    printf("Usage: %s", proc);
    for (unsigned i = 0; i < OPT_COUNT; i++)
    {
        if (opts[i].hasArg)
            printf(" [%s %s]", opts[i].name, opts[i].desc);
        else
            printf(" [%s]", opts[i].name);
    }
    printf(" IP地址\n");

    printf("       %s\n", "==================================");
    printf("        %-5s%-9s%-12s%s\n", "参数", "附加参数", "范围", "默认值");
    printf("       %s\n", "==================================");
    for (unsigned i = 0; i < OPT_COUNT; i++)
    {
        char range[40];
        snprintf(range, sizeof(range), "[%d..%d]", opts[i].minVal, opts[i].maxVal);
        printf("        %-5s%-9d%-12s%d\n",
               opts[i].name, opts[i].hasArg, range, opts[i].defVal);
    }
    printf("       %s\n", "==================================");
}

static bool validIp(const char *s)
{
    int part = 0, num = 0, digits = 0;
    if (s == NULL || *s == '\0')
        return false;
    for (const char *p = s; ; p++)
    {
        if (*p == '.' || *p == '\0')
        {
            if (digits == 0 || digits > 3)
                return false;
            if (num > 255)
                return false;
            part++;
            num = 0;
            digits = 0;
            if (*p == '\0')
                break;
            continue;
        }
        if (!isdigit((unsigned char)*p))
            return false;
        num = num * 10 + (*p - '0');
        digits++;
    }
    return part == 4;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printUsage(argv[0]);
        return 0;
    }

    const char *ip = argv[argc - 1];
    if (!validIp(ip))
    {
        printf("IP地址错误\n");
        return 0;
    }

    for (unsigned i = 0; i < OPT_COUNT; i++)
        opts[i].value = opts[i].defVal;

    int i = 1;
    while (i < argc - 1)
    {
        const char *a = argv[i];
        if (a[0] != '-')
        {
            printf("参数%s不是以-开头的合法参数\n", a);
            return 0;
        }

        int found = -1;
        for (unsigned j = 0; j < OPT_COUNT; j++)
        {
            if (strcmp(a, opts[j].name) == 0)
            {
                found = (int)j;
                break;
            }
        }
        if (found < 0)
        {
            printf("参数%s不存在\n", a);
            return 0;
        }

        if (opts[found].hasArg)
        {
            if (i + 1 >= argc - 1 || argv[i + 1][0] == '-')
            {
                printf("参数%s没有后续参数\n", a);
                return 0;
            }
            int v = atoi(argv[i + 1]);
            if (v < opts[found].minVal || v > opts[found].maxVal)
                v = opts[found].defVal;
            opts[found].value = v;
            i += 2;
        }
        else
        {
            opts[found].value = 1;
            i += 1;
        }
    }

    printf("参数检查通过\n");
    printf("-l 参数：%d\n", opts[0].value);
    printf("-n 参数：%d\n", opts[1].value);
    printf("-t 参数：%d\n", opts[2].value);
    printf("IP地址：%s\n", ip);

    return 0;
}