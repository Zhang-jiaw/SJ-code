#include "color_linez.h"
#include <cstdlib>
#include <ctime>
void init_game(Game& g, int rows, int cols) 
{
    g.rows = rows;
    g.cols = cols;
    g.score = 0;
    g.ball_count = 0;
    g.show_next = false;
    g.show_stat = false;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            g.board[i][j] = 0;
    for (int i = 0; i < MAX_SIZE * MAX_SIZE; ++i)
        g.balls[i].exist = false;
    srand((unsigned)time(NULL));
}
void gen_rand_balls(Game& g, int cnt) 
{
    int gen = 0;
    while (gen < cnt) 
    {
        int x = rand() % g.rows;
        int y = rand() % g.cols;
        if (g.board[x][y] == 0) 
        {
            int c = 1 + rand() % 7;
            g.board[x][y] = c;
            g.balls[gen].x = x;
            g.balls[gen].y = y;
            g.balls[gen].color = c;
            g.balls[gen].exist = true;
            gen++;
            g.ball_count++;
        }
    }
}
void gen_60_percent(Game& g)
{
    int total = g.rows * g.cols;
    int need = total * 6 / 10;
    gen_rand_balls(g, need - g.ball_count);
}
bool find_path(int rows, int cols, int board[][MAX_SIZE], int sx, int sy, int ex, int ey, int path[][2], int& len)
{
    if (sx < 0 || sx >= rows || sy < 0 || sy >= cols) return false;
    if (ex < 0 || ex >= rows || ey < 0 || ey >= cols) return false;
    if (sx == ex && sy == ey)
    {
        len = 1;
        path[0][0] = sx;
        path[0][1] = sy;
        return true;
    }
    static bool vis[MAX_SIZE][MAX_SIZE];
    static int pre[MAX_SIZE][MAX_SIZE][2];
    static int q[MAX_SIZE * MAX_SIZE][2];
    for (int i = 0; i < MAX_SIZE; i++)
        for (int j = 0; j < MAX_SIZE; j++)
            vis[i][j] = false;
    const int dx[] = { -1, 1, 0, 0 };
    const int dy[] = { 0, 0, -1, 1 };
    int head = 0, tail = 0;
    q[tail][0] = sx;
    q[tail][1] = sy;
    tail++;
    vis[sx][sy] = true;
    pre[sx][sy][0] = -1;
    pre[sx][sy][1] = -1;
    while (head < tail)
    {
        int x = q[head][0];
        int y = q[head][1];
        head++;
        for (int d = 0; d < 4; d++)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols)
            {
                if (!vis[nx][ny] && board[nx][ny] == 0)
                {
                    vis[nx][ny] = true;
                    pre[nx][ny][0] = x;
                    pre[nx][ny][1] = y;
                    q[tail][0] = nx;
                    q[tail][1] = ny;
                    tail++;
                    if (nx == ex && ny == ey)
                    {
                        len = 0;
                        int cx = ex, cy = ey;
                        while (cx != -1)
                        {
                            path[len][0] = cx;
                            path[len][1] = cy;
                            len++;
                            int tx = pre[cx][cy][0];
                            int ty = pre[cx][cy][1];
                            cx = tx;
                            cy = ty;
                        }
                        for (int i = 0; i < len / 2; i++)
                        {
                            int t0 = path[i][0];
                            int t1 = path[i][1];
                            path[i][0] = path[len - 1 - i][0];
                            path[i][1] = path[len - 1 - i][1];
                            path[len - 1 - i][0] = t0;
                            path[len - 1 - i][1] = t1;
                        }
                        return true;
                    }
                }
            }
        }
    }
    len = 0;
    return false;
}
bool check_line(Game& g, int x, int y, int& del_cnt)
{
    int c = g.board[x][y];
    if (c == 0) return false;
    del_cnt = 0;
    int dir[4][2] = { {1,0},{0,1},{1,1},{1,-1} };
    bool del = false;
    for (int d = 0; d < 4; ++d) 
    {
        int dx = dir[d][0];
        int dy = dir[d][1];
        int cnt = 1;
        int px = x + dx, py = y + dy;
        while (px >= 0 && px < g.rows && py >= 0 && py < g.cols && g.board[px][py] == c)
        {
            cnt++;
            px += dx;
            py += dy;
        }
        px = x - dx; py = y - dy;
        while (px >= 0 && px < g.rows && py >= 0 && py < g.cols && g.board[px][py] == c)
        {
            cnt++;
            px -= dx;
            py -= dy;
        }
        if (cnt >= 5) 
        {
            del = true;
            del_cnt += cnt;
            px = x; py = y;
            for (int i = 0; i < cnt; ++i) 
            {
                g.board[px][py] = 0;
                px += dx;
                py += dy;
            }
        }
    }
    if (del) g.score += (del_cnt - 1) * (del_cnt - 2);
    return del;
}
bool is_full(Game& g) 
{
    for (int i = 0; i < g.rows; ++i)      
        for (int j = 0; j < g.cols; ++j)   
            if (g.board[i][j] == 0) return false;
    return true;
}