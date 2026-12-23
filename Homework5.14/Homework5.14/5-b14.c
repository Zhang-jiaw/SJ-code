/*2553032 汤家铭 2551656 刘锐扬 2551447 许俊宁 2552743 马天阳 2551451 于佰宁 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define ROW 10
#define COL 26
int main()
{
    char map[ROW][COL];
    int mine_count = 0;
    int i, j;
    for (i = 0; i < ROW; i++)
    {
        for (j = 0; j < COL; j++)
        {
            char c;
            while (1)
            {
                c = getchar();
                if (c != ' ' && c != '\n' && c != '\t')
                    break;
            }
            map[i][j] = c;
            if (c == '*')
                mine_count++;
        }
    }
    if (mine_count != 50)
    {
        printf("错误 1\n");
        return 0;
    }
    int valid = 1;
    for (i = 0; i < ROW; i++)
    {
        for (j = 0; j < COL; j++)
        {
            if (map[i][j] == '*')
                continue;
            int cnt = 0;
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (di == 0 && dj == 0)
                        continue;
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < ROW && nj >= 0 && nj < COL)
                    {
                        if (map[ni][nj] == '*')
                            cnt++;
                    }
                }
            }
            if ((map[i][j] - '0') != cnt)
            {
                valid = 0;
                goto end_check;
            }
        }
    }
end_check:
    if (!valid)
    {
        printf("错误 2\n");
    }
    else
    {
        printf("正确\n");
    }
    return 0;
}