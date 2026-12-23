#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
const int ROW = 12;
const int COL = 28;
const int MINE_COUNT = 50;
int main() 
{
    srand((unsigned int)time(NULL));
    int map[ROW][COL] = { 0 };
    int minePlaced = 0;
    while (minePlaced < MINE_COUNT)
    {
        int r = rand() % 10 + 1;
        int c = rand() % 26 + 1;
        if (map[r][c] != -1)
        { 
            map[r][c] = -1;
            minePlaced++;
        }
    }
    for (int i = 1; i <= 10; i++) 
    {
        for (int j = 1; j <= 26; j++) 
        {
            if (map[i][j] == -1) continue; 
            int count = 0;
            for (int dr = -1; dr <= 1; dr++) 
            {
                for (int dc = -1; dc <= 1; dc++) 
                {
                    if (dr == 0 && dc == 0) continue; 
                    if (map[i + dr][j + dc] == -1)
                    {
                        count++;
                    }
                }
            }
            map[i][j] = count;
        }
    }
    for (int i = 1; i <= 10; i++) 
    {
        for (int j = 1; j <= 26; j++)
        {
            if (map[i][j] == -1)
            {
                cout << "* ";
            }
            else 
            {
                cout << map[i][j] << " ";
            }
        }
        cout << endl;
    }
    return 0;
}