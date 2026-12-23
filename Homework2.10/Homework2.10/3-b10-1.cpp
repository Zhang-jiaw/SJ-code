#include <iostream>
#include <iomanip>
using namespace std;
int main()
{
    int a, b, c, no = 0;
    for (a = 123; a < 650; a++)
    {
        int n1 = a / 100, n2 = a / 10 % 10, n3 = a % 10;
        if (n1 == 0 || n2 == 0 || n3 == 0 || n1 == n2 || n1 == n3 || n2 == n3)
            continue;
        for (b = a + 1; b < (1953 - a) / 2; b++)
        {
            int n4 = b / 100, n5 = b / 10 % 10, n6 = b % 10;
            if (n4 == 0 || n5 == 0 || n6 == 0 ||n4 == n5 || n4 == n6 || n5 == n6 ||n4 == n1 || n4 == n2 || n4 == n3 ||n5 == n1 || n5 == n2 || n5 == n3 || n6 == n1 || n6 == n2 || n6 == n3)
                continue;
            c = 1953 - a - b;
            if (c <= b || c >= 1000)
                continue;
            int n7 = c / 100, n8 = c / 10 % 10, n9 = c % 10;
            if (n7 == 0 || n8 == 0 || n9 == 0 ||n7 == n8 || n7 == n9 || n8 == n9 ||n7 == n1 || n7 == n2 || n7 == n3 || n7 == n4 || n7 == n5 || n7 == n6 ||n8 == n1 || n8 == n2 || n8 == n3 || n8 == n4 || n8 == n5 || n8 == n6 ||n9 == n1 || n9 == n2 || n9 == n3 || n9 == n4 || n9 == n5 || n9 == n6)
                continue;
            no++;
            cout << "No." << setw(3) << no << ": " << a << "+" << b << "+" << c << "=1953" << endl;
        }
    }
    return 0;
}