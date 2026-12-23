#include <stdio.h>

int main()
{
#if defined(_MSC_VER)
    printf("VS2026\n");
#elif defined(__GNUC__) && defined(_WIN32)
    printf("gcc for Windows\n");
#elif defined(__GNUC__) && defined(__linux__)
    printf("gcc for Linux\n");
#endif

    return 0;
}