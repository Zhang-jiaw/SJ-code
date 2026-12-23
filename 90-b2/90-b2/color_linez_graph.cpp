#include "color_linez.h"
void draw_frame_plain(int rows, int cols) 
{
    cct_cls();
    int ox = 5, oy = 2;
    cct_showstr(ox, oy - 1, "©³");
    cct_showstr(ox + 4 * cols, oy - 1, "©·");
    cct_showstr(ox, oy + 2 * rows, "©»");
    cct_showstr(ox + 4 * cols, oy + 2 * rows, "©¿");
    for (int j = 0; j < cols; j++)
        cct_showstr(ox + 2 + j * 4, oy - 1, "©¥");
    for (int j = 0; j < cols; j++)
        cct_showstr(ox + 2 + j * 4, oy + 2 * rows, "©¥");
    for (int i = 0; i < rows; i++) {
        cct_showstr(ox, oy + 1 + i * 2, "©§");
        cct_showstr(ox + 4 * cols, oy + 1 + i * 2, "©§");
    }
}
void draw_frame_line(int rows, int cols)
{
    cct_cls();
    int ox = 5;
    int oy = 2;
    cct_showstr(ox, oy, "¨X", COLOR_BLACK, COLOR_WHITE);
    for (int j = 0; j < cols; j++) 
    {
        cct_showstr(ox + 2 + j * 4, oy, "¨T", COLOR_BLACK, COLOR_WHITE);
        if (j != cols - 1)
            cct_showstr(ox + 4 + j * 4, oy, "¨j", COLOR_BLACK, COLOR_WHITE);
    }
    cct_showstr(ox + 4 * cols, oy, "¨[", COLOR_BLACK, COLOR_WHITE);
    for (int i = 0; i < rows; i++)
    {
        int y = oy + 1 + i * 2;
        cct_showstr(ox, y, "¨U", COLOR_BLACK, COLOR_WHITE);
        for (int j = 0; j < cols; j++) {
            cct_showstr(ox + 2 + j * 4, y, " ", COLOR_BLACK, COLOR_WHITE);
            if (j != cols - 1)
                cct_showstr(ox + 4 + j * 4, y, "¨U", COLOR_BLACK, COLOR_WHITE);
        }
        cct_showstr(ox + 4 * cols, y, "¨U", COLOR_BLACK, COLOR_WHITE);
        if (i != rows - 1) 
        {
            int y2 = y + 1;
            cct_showstr(ox, y2, "¨d", COLOR_BLACK, COLOR_WHITE);
            for (int j = 0; j < cols; j++)
            {
                cct_showstr(ox + 2 + j * 4, y2, "¨T", COLOR_BLACK, COLOR_WHITE);
                if (j != cols - 1)
                    cct_showstr(ox + 4 + j * 4, y2, "¨p", COLOR_BLACK, COLOR_WHITE);
            }
            cct_showstr(ox + 4 * cols, y2, "¨g", COLOR_BLACK, COLOR_WHITE);
        }
    }
    int y_bottom = oy + 1 + 2 * (rows - 1) + 1;
    cct_showstr(ox, y_bottom, "¨^", COLOR_BLACK, COLOR_WHITE);
    for (int j = 0; j < cols; j++) 
    {
        cct_showstr(ox + 2 + j * 4, y_bottom, "¨T", COLOR_BLACK, COLOR_WHITE);
        if (j != cols - 1)
            cct_showstr(ox + 4 + j * 4, y_bottom, "¨m", COLOR_BLACK, COLOR_WHITE);
    }
    cct_showstr(ox + 4 * cols, y_bottom, "¨a", COLOR_BLACK, COLOR_WHITE);
}
int sel_i = -1, sel_j = -1;
void draw_balls(Game& g)
{
    int ox = 5;
    int oy = 2;
    for (int i = 0; i < g.rows; ++i)
    {
        for (int j = 0; j < g.cols; ++j)
        {
            if (g.board[i][j] != 0)
            {
                int x = ox + 2 + j * 4;
                int y = oy + 1 + i * 2;
                int color = g.board[i][j];
                if (i == sel_i && j == sel_j)
                {
                    cct_showch(x, y, 'O', color + 3, COLOR_HWHITE, 1);
                }
                else
                {
                    cct_showch(x, y, '0', COLOR_BLACK, color + 3, 1);
                }
            }
        }
    }
}
void draw_move_anim(Game& g, int sx, int sy, int ex, int ey, int path[][2], int len)
{
    int ox = 5;
    int oy = 2;
    int ball_color = g.board[sx][sy];
    for (int i = 0; i < len; i++)
    {
        int r = path[i][0];
        int c = path[i][1];
        int x = ox + 2 + c * 4;
        int y = oy + 1 + r * 2;
        cct_showch(x, y, 'O', COLOR_BLACK, COLOR_HYELLOW, 1);
        cct_delay(100);
        cct_showch(x, y, ' ', COLOR_BLACK, COLOR_WHITE, 1);
    }
    g.board[sx][sy] = 0;
    g.board[ex][ey] = ball_color;
    draw_balls(g);
}
void show_status(Game& g) 
{
    cct_showint(60, 2, g.score, COLOR_BLACK, COLOR_HYELLOW);
    if (g.show_stat) 
    {
        cct_showstr(60, 4, "STAT ON", COLOR_BLACK, COLOR_HGREEN);
    }
    if (g.show_next) 
    {
        cct_showstr(60, 6, "NEXT:", COLOR_BLACK, COLOR_HCYAN);
        for (int i = 0; i < 3; i++)
        {
            cct_showch(70 + i * 4, 6, 'O', COLOR_BLACK, g.next[i] + 3);
        }
    }
}