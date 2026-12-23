#include <iostream>
using namespace std;
unsigned char r1, a = 20, b = 127;
signed char r2, c = -20, d = -127;
int main()
{
    r1 = a + b;
    r2 = c + d;
    cout << r1 << r2 << endl;
    return 0;
}