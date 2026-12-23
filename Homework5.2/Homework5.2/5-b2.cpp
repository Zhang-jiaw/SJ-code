#include <iostream>
using namespace std;
int main()
{
    int lights[101] = { 0 };
    for (int person = 1; person <= 100; ++person)
    {
        for (int light = person; light <= 100; light += person)
        {
            lights[light] = 1 - lights[light];
        }
    }
    bool first = true;
    for (int i = 1; i <= 100; ++i)
    {
        if (lights[i] == 1)
        {
            if (!first)
            {
                cout << " ";
            }
            cout << i;
            first = false;
        }
    }
    cout << endl;
    return 0;
}