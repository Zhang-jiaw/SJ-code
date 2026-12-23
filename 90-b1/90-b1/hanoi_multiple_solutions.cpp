#include "hanoi.h"
#include "cmd_console_tools.h"
#include "cmd_hdc_tools.h"
void hdc_rect(HDC hdc, int x1, int y1, int x2, int y2, COLORREF color) 
{
    HPEN hOldPen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    HBRUSH hBrush = CreateSolidBrush(color);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
    Rectangle(hdc, x1, y1, x2, y2);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hBrush);
    SelectObject(hdc, hOldPen);
}
void hanoi(int n, int s, int t, int m, int mode) 
{
    if (n == 0) 
        return;
    hanoi(n - 1, s, m, t, mode);
    g_total_steps++;
    int disk = g_disk_stack[s][g_disk_count[s]];
    g_disk_count[s]--;
    g_disk_count[t]++;
    g_disk_stack[t][g_disk_count[t]] = disk;
    char ch[] = { 'A','B','C' };
    if (mode == 1) 
    {
        printf("%d# %c---->%c\n", disk, ch[s], ch[t]);
    }
    else if (mode == 2) 
    {
        printf("第%2d步(%d#: %c--->%c)\n", g_total_steps, disk, ch[s], ch[t]);
    }
    else if (mode == 3) 
    {
        show_vertical_horizontal(s, t, disk);
    }
    else if (mode == 8) 
    {
        move_disk_animate(s, t);
    }
    hanoi(n - 1, m, t, s, mode);
}
void solve_graphic_3() 
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_total_steps = 0;
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    for (int i = 0; i < 3; ++i) 
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; --i)
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    hanoi(n, s, t, m, 1);
}
void solve_graphic_4()
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_total_steps = 0;
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    for (int i = 0; i < 3; ++i) 
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; --i)
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    cct_cls();
    hanoi(n, s, t, m, 3);
}
void solve_graphic_5() 
{
    cct_cls();
    HDC hdc = GetDC(GetConsoleWindow());
    clear_drawing_area();
    draw_all_pillars(hdc);
    ReleaseDC(GetConsoleWindow(), hdc);
    Sleep(HDC_Init_Delay);
    system("pause");
}
void solve_graphic_6()
{
    int n, s, t;
    input_params(n, s, t);
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    for (int i = 0; i < 3; i++)
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; i--) 
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    redraw_all();
    system("pause");
}
void solve_graphic_7()
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    g_total_steps = 0;
    for (int i = 0; i < 3; ++i)
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; --i) 
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    cct_cls();
    HDC hdc = GetDC(GetConsoleWindow());
    clear_drawing_area();
    draw_all_pillars(hdc);
    redraw_all();
    move_disk_animate(s, m);
    ReleaseDC(GetConsoleWindow(), hdc);
    system("pause");
}
void solve_graphic_8() 
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_total_steps = 0;
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    for (int i = 0; i < 3; ++i)
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; --i) 
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    cct_cls();
    HDC hdc = GetDC(GetConsoleWindow());
    clear_drawing_area();
    draw_all_pillars(hdc);
    redraw_all();
    hanoi(n, s, t, m, 8);
    ReleaseDC(GetConsoleWindow(), hdc);
    system("pause");
}
void solve_graphic_9()
{
    int n, s, t;
    input_params(n, s, t);
    g_n = n;
    g_start = 'A' + s;
    g_target = 'A' + t;
    g_total_steps = 0;
    for (int i = 0; i < 3; ++i)
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; --i) 
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    cct_cls();
    HDC hdc = GetDC(GetConsoleWindow());
    clear_drawing_area();
    draw_all_pillars(hdc);
    redraw_all();
    while (true) 
    {
        if (g_disk_count[t] == n) 
        {
            std::cout << "\n游戏结束！总步数：" << g_total_steps << std::endl;
            break;
        }
        char from_ch, to_ch;
        std::cout << "\n输入移动（如 AB）：";
        std::cin >> from_ch >> to_ch;
        from_ch = toupper(from_ch);
        to_ch = toupper(to_ch);
        int from = from_ch - 'A';
        int to = to_ch - 'A';
        if (from < 0 || from>2 || to < 0 || to>2 || from == to) 
        {
            std::cout << "输入无效！" << std::endl; continue;
        }
        if (g_disk_count[from] == 0)
        {
            std::cout << "源柱无盘子！" << std::endl; continue;
        }
        int topf = g_disk_stack[from][g_disk_count[from]];
        int topt = (g_disk_count[to] == 0) ? 999 : g_disk_stack[to][g_disk_count[to]];
        if (topf > topt) 
        {
            std::cout << "大盘不能压小盘！" << std::endl; continue;
        }
        g_total_steps++;
        move_disk_animate(from, to);
    }
    ReleaseDC(GetConsoleWindow(), hdc);
    system("pause");
}
void clear_drawing_area() 
{
    HDC hdc = GetDC(GetConsoleWindow());
    RECT rc;
    GetClientRect(GetConsoleWindow(), &rc);
    HBRUSH brush = CreateSolidBrush(HDC_COLOR[0]);
    FillRect(hdc, &rc, brush);
    DeleteObject(brush);
    ReleaseDC(GetConsoleWindow(), hdc);
}
void draw_one_pillar(int idx, HDC hdc)
{
    int centerX = HDC_Start_X + idx * (HDC_Underpan_Distance * 3.2);
    int base_w = HDC_Base_Width * 30;
    int base_h = HDC_Base_High * 2;
    int pillar_h = 14 * HDC_Base_High;
    HBRUSH br = CreateSolidBrush(HDC_COLOR[11]);
    HPEN pen = CreatePen(PS_SOLID, 1, HDC_COLOR[11]);
    HBRUSH old_br = (HBRUSH)SelectObject(hdc, br);
    HPEN old_pen = (HPEN)SelectObject(hdc, pen);
    Rectangle(hdc, centerX - base_w / 2, HDC_Start_Y,centerX + base_w / 2, HDC_Start_Y + base_h);
    Rectangle(hdc, centerX - HDC_Base_Width / 2, HDC_Start_Y - pillar_h,centerX + HDC_Base_Width / 2, HDC_Start_Y);
    SelectObject(hdc, old_br);
    SelectObject(hdc, old_pen);
    DeleteObject(br);
    DeleteObject(pen);
}
void draw_all_pillars(HDC hdc)
{
    draw_one_pillar(0, hdc);
    draw_one_pillar(1, hdc);
    draw_one_pillar(2, hdc);
}
void draw_disk(int diskNum, int colIdx, int y, HDC hdc)
{
    int centerX = HDC_Start_X + colIdx * (HDC_Underpan_Distance * 3.2);
    int w = HDC_Base_Width * (2 + diskNum * 2);
    int h = HDC_Base_High;
    HBRUSH br = CreateSolidBrush(HDC_COLOR[diskNum]);
    HPEN pen = CreatePen(PS_SOLID, 1, HDC_COLOR[diskNum]);
    HBRUSH old_br = (HBRUSH)SelectObject(hdc, br);
    HPEN old_pen = (HPEN)SelectObject(hdc, pen);
    Rectangle(hdc, centerX - w / 2, y, centerX + w / 2, y + h);
    SelectObject(hdc, old_br);
    SelectObject(hdc, old_pen);
    DeleteObject(br);
    DeleteObject(pen);
}
void redraw_all() 
{
    clear_drawing_area();
    HDC hdc = GetDC(GetConsoleWindow());
    draw_all_pillars(hdc);
    for (int col = 0; col < 3; col++) 
    {
        for (int i = 1; i <= g_disk_count[col]; i++) 
        {
            int d = g_disk_stack[col][i];
            int y = HDC_Start_Y - i * HDC_Base_High;
            draw_disk(d, col, y, hdc);
        }
    }
    ReleaseDC(GetConsoleWindow(), hdc);
}
void move_disk_animate(int from, int to)
{
    int disk = g_disk_stack[from][g_disk_count[from]];
    int fromX = HDC_Start_X + from * (HDC_Underpan_Distance * 3.2);
    int toX = HDC_Start_X + to * (HDC_Underpan_Distance * 3.2);
    int startY = HDC_Start_Y - g_disk_count[from] * HDC_Base_High;
    HDC hdc = GetDC(GetConsoleWindow());
    for (int y = startY; y > HDC_Top_Y; y -= HDC_Step_Y) 
    {
        redraw_all();
        draw_disk(disk, from, y, hdc);
        Sleep(4);
    }
    int step = toX > fromX ? HDC_Step_X : -HDC_Step_X;
    for (int x = fromX; x != toX; x += step) 
    {
        redraw_all();
        draw_disk(disk, 0, HDC_Top_Y, hdc);
        Sleep(4);
    }
    int targetY = HDC_Start_Y - (g_disk_count[to] + 1) * HDC_Base_High;
    for (int y = HDC_Top_Y; y <= targetY; y += HDC_Step_Y) 
    {
        redraw_all();
        draw_disk(disk, to, y, hdc);
        Sleep(4);
    }
    ReleaseDC(GetConsoleWindow(), hdc);
    g_disk_count[from]--;
    g_disk_count[to]++;
    g_disk_stack[to][g_disk_count[to]] = disk;
    redraw_all();
}
