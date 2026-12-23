#include <iostream>
#include <cstdio>
using namespace std;

int main()
{
    char a[80];

#if defined(__GNUC__) && defined(_WIN32)
    gets_s(a, sizeof(a));
#elif defined(_MSC_VER)
    gets_s(a);
#elif defined(__GNUC__) && defined(__linux__)
    fgets(a, sizeof(a), stdin);
#endif

    cout << a << endl;
    return 0;
}