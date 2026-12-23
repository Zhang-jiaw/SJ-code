#pragma once
#include "cmd_console_tools.h"
void to_be_continued(const char* prompt, const int X = 0, const int Y = 22);
const int MIN_SIZE = 7;
const int MAX_SIZE = 9;
struct Ball 
{
    int x, y;
    int color;
    bool exist;
};
struct Game
{
    int rows;    
    int cols;    
    int score;
    int ball_count;
    bool show_next;
    bool show_stat;
    int board[MAX_SIZE][MAX_SIZE];
    Ball balls[MAX_SIZE * MAX_SIZE];
    int next[3];
};
void init_game(Game& g, int rows, int cols);
void gen_rand_balls(Game& g, int cnt);
void gen_60_percent(Game& g);
bool find_path(int rows,int cols, int board[][MAX_SIZE], int sx, int sy, int ex, int ey, int path[][2], int& len);
bool check_line(Game& g, int x, int y, int& del_cnt);
bool is_full(Game& g);
void draw_frame_plain(int rows, int cols);
void draw_frame_line(int rows,int cols);
void draw_balls(Game& g);
void draw_move_anim(Game& g, int sx, int sy, int ex, int ey, int path[][2], int len);
void show_status(Game& g);
void show_menu();
char menu_select();
void input_size(int& rows, int& cols);
void wait_end();
void menu_A();
void menu_B();
void menu_C();
void menu_D();
void menu_E();
void menu_F();
void menu_G();