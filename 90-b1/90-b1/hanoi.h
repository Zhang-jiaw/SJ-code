#ifndef HANOI_H
#define HANOI_H
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <windows.h>
#include "hanoi_const_value.h"
#include <conio.h>  
extern int g_total_steps;
extern int g_disk_count[3];
extern int g_disk_stack[3][MAX_LAYER + 1];
extern int g_delay;
extern int g_n;
extern char g_start, g_target;
void reset_console_color();
void show_menu();
int select_menu();
void input_params(int& n, int& s, int& t);
void hanoi(int n, int s, int t, int m, int mode);
void solve_basic();
void solve_steps();
void show_horizontal(int s, int t, int disk_num);
void show_vertical_horizontal(int s, int t, int disk_num);
void clear_drawing_area();
void draw_one_pillar(int idx, HDC hdc);
void draw_all_pillars(HDC hdc);
void draw_disk(int diskNum, int colIdx, int y, HDC hdc);
void redraw_all();
void move_disk_animate(int from, int to);
void solve_graphic_3();
void solve_graphic_4();
void solve_graphic_5();
void solve_graphic_6();
void solve_graphic_7();
void solve_graphic_8();
void solve_graphic_9();
#endif
