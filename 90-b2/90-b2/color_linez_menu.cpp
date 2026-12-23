#define _CRT_SECURE_NO_WARNINGS
#include "color_linez.h"
#include <iostream>
#include <windows.h>   
#include <cstdio>      
#include <cstring>
extern int sel_i;
extern int sel_j;
using namespace std;
using namespace std;
void show_menu() 
{
    cct_cls();
    cct_setcolor(COLOR_BLACK, COLOR_HWHITE);
    cct_showstr(0, 1, "===== Color Linez 彩球游戏 =====");
    cct_showstr(0, 3, "A. 内部数组：随机5球");
    cct_showstr(0, 4, "B. 内部数组：60%球+路径");
    cct_showstr(0, 5, "C. 内部数组：完整版");
    cct_showstr(0, 6, "D. 图形：无分隔线+5球");
    cct_showstr(0, 7, "E. 图形：有分隔线+5球");
    cct_showstr(0, 8, "F. 图形：鼠标移动");
    cct_showstr(0, 9, "G. 图形：完整版游戏");
    cct_showstr(0, 10, "Q. 退出");
    cct_showstr(0, 13, "请选择：");
}
char menu_select() 
{
    char ch;
    cin >> ch;
    return ch;
}
void input_size(int& rows, int& cols) 
{
    cct_showstr(0, 15, "输入棋盘行数(7-9)：\n");
    cin >> rows;
    if (rows < MIN_SIZE) rows = MIN_SIZE;
    if (rows > MAX_SIZE) rows = MAX_SIZE;
    cct_showstr(0, 17, "输入棋盘列数(7-9)：\n");
    cin >> cols;
    if (cols < MIN_SIZE) cols = MIN_SIZE;
    if (cols > MAX_SIZE) cols = MAX_SIZE;
}
void menu_A() 
{
    int rows, cols;
    input_size(rows, cols); 
    Game g;
    init_game(g, rows, cols); 
    gen_rand_balls(g, 5);
    cct_cls();
    cout << "初始数组：" << endl;
    cout << " |";
    for (int j = 1; j <= 9; ++j)
    {
        cout << " " << j << " ";
    }
    cout << endl;
    cout << "--+";
    for (int j = 1; j <= 9; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i)
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            int c = g.board[i][j];
            if (c == 0) 
            {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << " 0 ";
            }
            else {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE); 
            }
        }
        cout << endl;
    }
    cct_setcolor();
    wait_end();
}
void show_board_B(Game& g, int rows, int cols) 
{
    cout << "当前数组：" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;

    char row_char = 'A';
    for (int i = 0; i < rows; ++i) 
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            int c = g.board[i][j];
            if (c == 0) 
            {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
    cct_setcolor();
    cout << endl;
    cout << "下3个彩球的颜色分别是： ";
    for (int i = 0; i < 3; ++i)
    {
        cout << g.next[i] << " ";
    }
    cout << endl << endl;
}
void input_start_B(int& sx, int& sy, Game& g, int rows, int cols)
{
    char s_row;
    int s_col;
    while (true)
    {
        cout << "请以字母+数字形式[例：c2]输入要移动球的矩阵坐标：\n";
        cin >> s_row >> s_col;
        sx = toupper(s_row) - 'A';
        sy = s_col - 1;

        if (sx >= 0 && sx < rows && sy >= 0 && sy < cols && g.board[sx][sy] != 0)
        {
            cout << "输入为" << (char)('A' + sx) << "行" << (sy + 1) << "列" << endl;
            break;
        }
        cout << "起点位置无效或为空，请重新输入。\n" << endl;
    }
}
void input_end_B(int& ex, int& ey, Game& g, int rows, int cols)
{
    char e_row;
    int e_col;
    while (true) 
    {
        cout << "请以字母+数字形式[例：c2]输入要移动球的目的坐标：\n";
        cin >> e_row >> e_col;
        ex = toupper(e_row) - 'A';
        ey = e_col - 1;

        if (ex >= 0 && ex < rows && ey >= 0 && ey < cols && g.board[ex][ey] == 0)
        {
            break;
        }
        cout << "目标位置非空或越界，请重新输入。\n" << endl;
    }
}
void show_path_result(int path[][2], int len, int rows, int cols)
{
    cout << "查找结果数组：\n" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl << "--+";
    for (int j = 1; j <= cols; ++j)
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i) 
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j)
        {
            bool on_path = false;
            for (int k = 0; k < len; ++k) 
            {
                if (path[k][0] == i && path[k][1] == j) 
                {
                    on_path = true;
                    break;
                }
            }
            if (on_path) 
            {
                cct_setcolor(COLOR_BLACK, COLOR_HRED);
                cout << " * ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
            else 
            {
                cout << " 0 ";
            }
        }
        cout << endl;
    }
}
void show_moved_board_B(Game& g, int path[][2], int len, int sx, int sy, int ex, int ey, int rows, int cols) 
{
    cout << "移动路径(不同色标识)：\n" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i) 
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            bool on_path = false;
            for (int k = 0; k < len; ++k) 
            {
                if (path[k][0] == i && path[k][1] == j)
                {
                    on_path = true;
                    break;
                }
            }
            int c = g.board[i][j];
            if (on_path && i == sx && j == sy) 
            {
                cct_setcolor(COLOR_BLACK, g.board[ex][ey] + 3);
                cout << " " << g.board[ex][ey] << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
            else if (on_path && i == ex && j == ey)
            {
                cct_setcolor(COLOR_BLACK, COLOR_HYELLOW);
                cout << " 0 ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
            else if (c == 0)
            {
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
}
void menu_B() 
{
    int rows, cols;
    input_size(rows, cols);
    Game g;
    init_game(g, rows, cols);
    gen_60_percent(g);
    for (int i = 0; i < 3; ++i) 
    {
        g.next[i] = 1 + rand() % 7;
    }
    cct_cls();
    show_board_B(g, rows, cols);
    int sx, sy, ex, ey;
    input_start_B(sx, sy, g, rows, cols);
    input_end_B(ex, ey, g, rows, cols);
    int path[MAX_SIZE * MAX_SIZE][2];
    int len = 0;
    bool found = find_path(rows, cols, g.board, sx, sy, ex, ey, path, len);
    show_path_result(path, len, rows, cols);
    if (found) 
    {
        g.board[ex][ey] = g.board[sx][sy];
        g.board[sx][sy] = 0;
        show_moved_board_B(g, path, len, sx, sy, ex, ey, rows, cols);
    }
    else 
    {
        cout << "无法找到有效路径。\n" << endl;
    }
    wait_end();
}
void show_board(Game& g, int rows, int cols) 
{
    cout << "当前数组：" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i) 
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            int c = g.board[i][j];
            if (c == 0) 
            {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
    cct_setcolor();
}
void show_next_balls(Game& g) 
{
    cout << endl;
    cout << "下3个彩球的颜色分别是： ";
    for (int i = 0; i < 3; ++i) 
    {
        cout << g.next[i] << " ";
    }
    cout << endl << endl;
}
void input_start_pos(int& sx, int& sy, Game& g, int rows, int cols)
{
    char s_row;
    int s_col;
    while (true) 
    {
        cout << "请以字母+数字形式[例：c2]输入要移动球的矩阵坐标：";
        cin >> s_row >> s_col;
        sx = toupper(s_row) - 'A';
        sy = s_col - 1;
        if (sx >= 0 && sx < rows && sy >= 0 && sy < cols && g.board[sx][sy] != 0)
        {
            cout << "输入为" << (char)('A' + sx) << "行" << (sy + 1) << "列" << endl;
            break;
        }
        cout << "起点位置无效或为空，请重新输入。" << endl;
    }
}
void input_end_pos(int& ex, int& ey, Game& g, int rows, int cols) 
{
    char e_row;
    int e_col;
    while (true)
    {
        cout << "请以字母+数字形式[例：c2]输入要移动球的目的坐标：";
        cin >> e_row >> e_col;
        ex = toupper(e_row) - 'A';
        ey = e_col - 1;
        if (ex >= 0 && ex < rows && ey >= 0 && ey < cols && g.board[ex][ey] == 0) 
        {
            cout << "输入为" << (char)('A' + ex) << "行" << (ey + 1) << "列" << endl;
            break;
        }
        cout << "目标位置非空或越界，请重新输入。" << endl;
    }
}
void show_moved_board(Game& g, int rows, int cols) 
{
    cout << endl;
    cout << "移动后的数组(不同色标识)：" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i)
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            int c = g.board[i][j];
            if (c == 0) 
            {
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
    cct_setcolor();
}
void process_score_and_newballs(Game& g, bool del, int del_cnt) 
{
    if (del)
    {
        int add_score = (del_cnt - 1) * (del_cnt - 2);
        g.score += add_score;
        cout << "本次得分：" << add_score << " 总得分：" << g.score << endl;
    }
    else
    {
        gen_rand_balls(g, 3);
        for (int i = 0; i < 3; ++i) 
        {
            g.next[i] = 1 + rand() % 7;
        }
        cout << "本次无得分，已生成3个新球。" << endl;
    }
}
void menu_C() 
{
    int rows, cols;
    input_size(rows, cols);
    Game g;
    init_game(g, rows, cols);
    gen_60_percent(g);
    g.score = 0;
    for (int i = 0; i < 3; ++i)
        g.next[i] = 1 + rand() % 7;
    while (true)
    {
        cct_cls();
        show_board(g, rows, cols);
        if (is_full(g)) 
        {
            cout << "棋盘已满，游戏结束！" << endl;
            cout << "最终得分：" << g.score << endl;
            break;
        }
        show_next_balls(g);
        int sx, sy, ex, ey;
        input_start_pos(sx, sy, g, rows, cols);
        input_end_pos(ex, ey, g, rows, cols);
        int path[MAX_SIZE * MAX_SIZE][2];
        int len = 0;
        bool found = find_path(rows, cols, g.board, sx, sy, ex, ey, path, len);
        if (!found) 
        {
            cout << "无法找到有效路径，请重新选择！" << endl;
            wait_end();
            continue;
        }
        g.board[ex][ey] = g.board[sx][sy];
        g.board[sx][sy] = 0;
        int del_cnt = 0;
        bool del = check_line(g, ex, ey, del_cnt);
        show_moved_board(g, rows, cols);
        process_score_and_newballs(g, del, del_cnt);
        wait_end();
    }
}
void menu_D() 
{
    int rows, cols;
    input_size(rows, cols);
    Game g;
    init_game(g, rows, cols);
    gen_rand_balls(g, 5);
    cct_cls();
    cout << "初始数组：" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl;
    cout << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i)
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j)
        {
            int c = g.board[i][j];
            if (c == 0) 
            {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
    cct_setcolor();
    cout << endl;
    cout << "按回车键显示图形...";
    cin.clear();
    while (cin.get() != '\n');
    cct_cls();
    draw_frame_plain(rows, cols); 
    draw_balls(g);               
    cct_gotoxy(0, 2 * rows + 4); 
    wait_end();
}
void menu_E()
{
    int rows, cols;
    input_size(rows, cols);
    Game g;
    init_game(g, rows, cols);
    gen_rand_balls(g, 5);
    cct_cls();
    cout << "初始数组：" << endl;
    cout << "  |";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << " " << j << " ";
    }
    cout << endl;
    cout << "--+";
    for (int j = 1; j <= cols; ++j) 
    {
        cout << "---";
    }
    cout << endl;
    char row_char = 'A';
    for (int i = 0; i < rows; ++i) 
    {
        cout << row_char++ << " |";
        for (int j = 0; j < cols; ++j) 
        {
            int c = g.board[i][j];
            if (c == 0)
            {
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                cout << " 0 ";
            }
            else 
            {
                cct_setcolor(COLOR_BLACK, c + 3);
                cout << " " << c << " ";
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            }
        }
        cout << endl;
    }
    cct_setcolor();
    cout << endl;
    cout << "按回车键显示图形...";
    cin.get();
    while (cin.get() != '\n'); 
    cct_cls();
    draw_frame_line(rows, cols); 
    draw_balls(g);              
    cct_gotoxy(0, 2 * rows + 4); 
    wait_end();
}
bool is_mouse_in_grid(int MX, int MY, int ox, int oy, int cols, int rows)
{
    int gx1 = ox + 2;
    int gx2 = ox + 2 + (cols - 1) * 4;
    int gy1 = oy + 1;
    int gy2 = oy + 1 + (rows - 1) * 2;
    return (MX >= gx1 && MX <= gx2 && MY >= gy1 && MY <= gy2);
}
void mouse_to_grid(int MX, int MY, int ox, int oy, int& i, int& j)
{
    j = (MX - ox - 2) / 4;
    i = (MY - oy - 1) / 2;
}
void show_msg(int y, const char* s, int fg = COLOR_WHITE)
{
    cct_gotoxy(0, y);
    for (int k = 0; k < 80; k++) putchar(' ');
    cct_gotoxy(0, y);
    cct_setcolor(COLOR_BLACK, fg);
    cout << s;
    cct_setcolor();
}
Game* init_game_and_draw(int& rows, int& cols, int& msg_y)
{
    input_size(rows, cols);
    Game* g = new Game;
    init_game(*g, rows, cols);
    gen_60_percent(*g);
    cct_cls();
    const int ox = 5, oy = 2;
    draw_frame_line(rows, cols);
    draw_balls(*g);
    msg_y = oy + rows * 2 + 2;
    return g;
}
bool handle_mouse_selection(int rows, int cols, Game* g, int& sx, int& sy, int& ex, int& ey, int msg_y)
{
    const int ox = 5, oy = 2;
    int state = 0;
    sx = sy = ex = ey = -1;
    cct_enable_mouse();
    while (true)
    {
        int MX, MY, act, k1, k2;
        int evt = cct_read_keyboard_and_mouse(MX, MY, act, k1, k2);

        if (evt == CCT_KEYBOARD_EVENT && k1 == '\r')
            break;
        if (evt != CCT_MOUSE_EVENT)
            continue;
        if (!is_mouse_in_grid(MX, MY, ox, oy, cols, rows))
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
        }
        else
        {
            int i, j;
            mouse_to_grid(MX, MY, ox, oy, i, j);
            char pos_buf[64];
            sprintf_s(pos_buf, sizeof(pos_buf), "[当前光标] 位置：行%c 列%d", 'A' + i, j + 1);
            show_msg(msg_y, pos_buf, COLOR_GREEN);
        }
        if (act == MOUSE_RIGHT_BUTTON_CLICK)
        {
            cct_disable_mouse();
            return false;
        }
        if (act != MOUSE_LEFT_BUTTON_CLICK)
            continue;
        if (!is_mouse_in_grid(MX, MY, ox, oy, cols, rows))
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
            continue;
        }
        int i, j;
        mouse_to_grid(MX, MY, ox, oy, i, j);
        if (i < 0 || i >= rows || j < 0 || j >= cols)
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
            continue;
        }
        if (state == 0)
        {
            if (g->board[i][j] == 0)
            {
                show_msg(msg_y, "请选择有球的格子", COLOR_RED);
                continue;
            }
            sx = i; sy = j;
            sel_i = i;
            sel_j = j;
            draw_frame_line(rows, cols);
            draw_balls(*g);
            state = 1;
            show_msg(msg_y, "已选球，请点空位", COLOR_YELLOW);
        }
        else
        {
            if (g->board[i][j] != 0)
            {
                show_msg(msg_y, "目标必须是空位", COLOR_RED);
                continue;
            }
            ex = i; ey = j;
            break;
        }
    }
    cct_disable_mouse();
    return (sx != -1 && sy != -1 && ex != -1 && ey != -1);
}
bool do_move_and_draw(int rows, int cols, Game* g, int sx, int sy, int ex, int ey, int msg_y)
{
    int path[2000][2];
    int len = 0;
    bool ok = find_path(rows, cols, g->board, sx, sy, ex, ey, path, len);
    if (!ok)
        return false;
    const int ox = 5, oy = 2;
    int ball_color = g->board[sx][sy];
    g->board[sx][sy] = 0;
    for (int step = 0; step < len; step++)
    {
        int cur_i = path[step][0];
        int cur_j = path[step][1];
        int x = ox + 2 + cur_j * 4;
        int y = oy + 1 + cur_i * 2;
        if (step > 0)
        {
            int prev_i = path[step - 1][0];
            int prev_j = path[step - 1][1];
            int px = ox + 2 + prev_j * 4;
            int py = oy + 1 + prev_i * 2;
            cct_showch(px, py, ' ', COLOR_BLACK, COLOR_WHITE);
        }
        cct_showch(x, y, 'O', COLOR_BLACK, ball_color + 3);
        Sleep(150);
    }
    g->board[ex][ey] = ball_color;
    int new_oy = oy + rows * 2 + 4;
    draw_frame_line(rows, cols);
    cct_gotoxy(ox, new_oy);
    draw_balls(*g);
    show_msg(msg_y, "移动完成！按回车退出", COLOR_GREEN);
    return true;
}
void menu_F()
{
    int rows, cols, msg_y;
    Game* g = init_game_and_draw(rows, cols, msg_y);
    bool moveSuccess = false;
    while (!moveSuccess)
    {
        int sx, sy, ex, ey;
        bool selectOk = handle_mouse_selection(rows, cols, g, sx, sy, ex, ey, msg_y);
        if (!selectOk)
        {
            show_msg(msg_y, "已取消操作", COLOR_YELLOW);
            break;
        }
        moveSuccess = do_move_and_draw(rows, cols, g, sx, sy, ex, ey, msg_y);
        if (!moveSuccess)
        {
            show_msg(msg_y, "无路可通，请重新选择球和空位", COLOR_RED);
        }
    }
    delete g;
    wait_end();
}
void draw_box_plainF(int ox, int oy, int w, int h)
{
    cct_showstr(ox, oy, "┏");
    cct_showstr(ox + w, oy, "┓");
    cct_showstr(ox, oy + h, "┗");
    cct_showstr(ox + w, oy + h, "┛");
    for (int i = 1; i < w; i++)
    {
        cct_showstr(ox + i, oy, "━");
        cct_showstr(ox + i, oy + h, "━");
    }
    for (int i = 1; i < h; i++)
    {
        cct_showstr(ox, oy + i, "┃");
        cct_showstr(ox + w, oy + i, "┃");
    }
}
void count_color_numF(Game& g, int rows, int cols, int cnt[])
{
    memset(cnt, 0, sizeof(int) * 8);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int c = g.board[i][j];
            if (c != 0)
                cnt[c]++;
        }
    }
}
void draw_box_plain(int ox, int oy, int w, int h)
{
    cct_showstr(ox, oy, "┏");
    cct_showstr(ox + w, oy, "┓");
    cct_showstr(ox, oy + h, "┗");
    cct_showstr(ox + w, oy + h, "┛");
    for (int i = 1; i < w; i++)
    {
        cct_showstr(ox + i, oy, "━");
        cct_showstr(ox + i, oy + h, "━");
    }
    for (int i = 1; i < h; i++) 
    {
        cct_showstr(ox, oy + i, "┃");
        cct_showstr(ox + w, oy + i, "┃");
    }
}
void count_color_num(Game& g, int rows, int cols, int cnt[])
{
    memset(cnt, 0, sizeof(int) * 8);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int c = g.board[i][j];
            if (c != 0) cnt[c]++;
        }
    }
}
void draw_score_panel(int x, int y, int score)
{
    draw_box_plain(x, y, 12, 3);
    cct_gotoxy(x + 2, y + 1);
    cout << "得分：" << score;
}
void draw_next_panel(int x, int y, int next[])
{
    draw_box_plain(x, y, 14, 4);
    for (int i = 0; i < 3; i++) 
    {
        cct_showch(x + 2 + i * 4, y + 1, 'O', COLOR_BLACK, next[i] + 3);
    }
}
void draw_color_stat_panel(int x, int y, Game& g, int rows, int cols)
{
    int cnt[8] = { 0 };
    count_color_num(g, rows, cols, cnt);
    int total = 0;
    for (int i = 1; i <= 7; i++) total += cnt[i];
    draw_box_plain(x, y, 26, 10);
    cct_gotoxy(x + 1, y + 1);
    printf(":%02d/(%.2f%%) 消除-%d", total, total * 100.0 / (rows * cols), 0);
    int line_y = y + 2;
    for (int c = 1; c <= 7; c++) 
    {
        cct_gotoxy(x + 1, ++line_y);
        cct_showch(x + 1, line_y, 'O', COLOR_BLACK, c + 3);
        double per = total == 0 ? 0 : cnt[c] * 100.0 / total;
        printf(":%02d/(%.2f%%) 消除-0", cnt[c], per);
    }
}
bool mouse_select_balls(int ox, int oy, int rows, int cols, int& sx, int& sy, int& ex, int& ey, Game& g, int msg_y)
{
    int state = 0;
    sx = sy = ex = ey = -1;
    int gx1 = ox + 2, gx2 = ox + 2 + (cols - 1) * 4;
    int gy1 = oy + 1, gy2 = oy + 1 + (rows - 1) * 2;
    cct_enable_mouse();
    while (true)
    {
        int MX, MY, MA, k1, k2;
        int evt = cct_read_keyboard_and_mouse(MX, MY, MA, k1, k2);
        if (evt == CCT_KEYBOARD_EVENT && k1 == '\r') break;
        if (evt != CCT_MOUSE_EVENT) continue;
        if (MA == MOUSE_RIGHT_BUTTON_CLICK) break;
        if (MX < gx1 || MX > gx2 || MY < gy1 || MY > gy2) 
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
        }
        else
        {
            int i = (MY - oy - 1) / 2;
            int j = (MX - ox - 2) / 4;
            if (i >= 0 && i < rows && j >= 0 && j < cols) 
            {
                char pos_buf[64];
                sprintf_s(pos_buf, sizeof(pos_buf), "[当前光标] 位置：行%c 列%d", 'A' + i, j + 1);
                show_msg(msg_y, pos_buf, COLOR_GREEN);
            }
        }
        if (MA != MOUSE_LEFT_BUTTON_CLICK) continue;
        if (MX < gx1 || MX > gx2 || MY < gy1 || MY > gy2)
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
            continue;
        }
        int j = (MX - ox - 2) / 4;
        int i = (MY - oy - 1) / 2;
        if (i < 0 || i >= rows || j < 0 || j >= cols) 
        {
            show_msg(msg_y, "[当前光标] 位置非法", COLOR_RED);
            continue;
        }
        if (state == 0) 
        {
            if (g.board[i][j] == 0) 
            {
                show_msg(msg_y, "请选择有球的格子", COLOR_RED);
                continue;
            }
            sx = i; sy = j;
            sel_i = i; sel_j = j;
            draw_frame_line(rows, cols);
            draw_balls(g);
            state = 1;
            show_msg(msg_y, "已选球，请点空位", COLOR_YELLOW);
        }
        else 
        {
            if (g.board[i][j] != 0) 
            {
                show_msg(msg_y, "目标必须是空位", COLOR_RED);
                continue;
            }
            ex = i; ey = j;
            break;
        }
    }
    cct_disable_mouse();
    sel_i = sel_j = -1; 
    return (sx != -1 && sy != -1 && ex != -1 && ey != -1);
}
bool move_and_animate(Game& g, int rows, int cols, int sx, int sy, int ex, int ey, int msg_y)
{
    int path[2000][2], len = 0;
    if (!find_path(rows, cols, g.board, sx, sy, ex, ey, path, len)) 
    {
        show_msg(msg_y, "无路可通，请重新选择", COLOR_RED);
        return false;
    }
    const int ox = 5, oy = 2;
    int ball_color = g.board[sx][sy];
    g.board[sx][sy] = 0;
    for (int step = 0; step < len; step++) 
    {
        int cur_i = path[step][0];
        int cur_j = path[step][1];
        int x = ox + 2 + cur_j * 4;
        int y = oy + 1 + cur_i * 2;
        if (step > 0)
        {
            int prev_i = path[step - 1][0];
            int prev_j = path[step - 1][1];
            int px = ox + 2 + prev_j * 4;
            int py = oy + 1 + prev_i * 2;
            cct_showch(px, py, ' ', COLOR_BLACK, COLOR_WHITE);
        }
        cct_showch(x, y, 'O', COLOR_BLACK, ball_color + 3);
        Sleep(150);
    }
    g.board[ex][ey] = ball_color;
    return true;
}
void spawn_next_balls(Game& g, int rows, int cols)
{
    int empty[2000][2];
    int count = 0;
    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            if (g.board[i][j] == 0) 
            {
                empty[count][0] = i;
                empty[count][1] = j;
                count++;
            }
        }
    }
    if (count < 3) return; 
    for (int k = 0; k < 3; k++)
    {
        int idx = rand() % count;
        int i = empty[idx][0];
        int j = empty[idx][1];
        g.board[i][j] = g.next[k];
        count--;
        empty[idx][0] = empty[count][0];
        empty[idx][1] = empty[count][1];
    }
    for (int k = 0; k < 3; k++)
    {
        g.next[k] = 1 + rand() % 7;
    }
}
void menu_G()
{
    int rows, cols;
    input_size(rows, cols);
    Game g;
    init_game(g, rows, cols);
    gen_rand_balls(g, 5); 
    g.score = 0;
    for (int i = 0; i < 3; i++) 
    {
        g.next[i] = 1 + rand() % 7;
    }
    cct_cls();
    cct_showstr(0, 0, "鼠标移动，左键单击选择，右键退出");
    int ox = 5, oy = 2;
    int msg_y = oy + rows * 2 + 2;
    int bx = ox + 4 * cols + 8, by = oy;
    int nx = bx, ny = by + 5;
    int cx = bx, cy = ny + 6;
    draw_frame_line(rows, cols);
    draw_balls(g);
    draw_score_panel(bx, by, g.score);
    draw_next_panel(nx, ny, g.next);
    draw_color_stat_panel(cx, cy, g, rows, cols);
    while (true) 
    {
        bool full = true;
        for (int i = 0; i < rows; i++) 
        {
            for (int j = 0; j < cols; j++) 
            {
                if (g.board[i][j] == 0) { full = false; break; }
            }
            if (!full) break;
        }
        if (full) 
        {
            show_msg(msg_y, "棋盘已满，游戏结束！", COLOR_HRED);
            break;
        }
        int sx, sy, ex, ey;
        bool ok = mouse_select_balls(ox, oy, rows, cols, sx, sy, ex, ey, g, msg_y);
        if (!ok) {
            show_msg(msg_y, "已退出游戏", COLOR_YELLOW);
            break;
        }
        bool moved = move_and_animate(g, rows, cols, sx, sy, ex, ey, msg_y);
        if (!moved) continue;
        int del = 0;
        if (check_line(g, ex, ey, del))
        {
            g.score += (del - 1) * (del - 2);
        }
        spawn_next_balls(g, rows, cols);
        cct_cls();
        cct_showstr(0, 0, "鼠标移动，左键单击选择，右键退出");
        draw_frame_line(rows, cols);
        draw_balls(g);
        draw_score_panel(bx, by, g.score);
        draw_next_panel(nx, ny, g.next);
        draw_color_stat_panel(cx, cy, g, rows, cols);
    }
    wait_end();
}
void wait_end()
{
    cct_setcolor();
    cin.clear();
    while (cin.get() != '\n');
    cout << endl;
    cout << "========================================" << endl;
    cout << "按回车键继续...";
    cin.get();
}