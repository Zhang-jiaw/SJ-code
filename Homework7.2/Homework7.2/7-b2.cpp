#include "7-b2.h"
#include "cmd_console_tools.h"
#include <cstring>
#include <iostream>
#include <conio.h>
using namespace std;
static int get_str_display_width(const char* str, int maxW);
static void draw_border(int x, int y, int innerW, int innerH, int bg, int fg);
static void draw_title(int x, int y, int innerW, const char* title, int bg, int fg);
static void draw_item(int x, int y, int innerW, const char* text, int bg, int fg);
static int count_menu_items(const char menu[][MAX_ITEM_LEN]);
int pop_menu(const char menu[][MAX_ITEM_LEN], const struct PopMenu* para)
{
    int x0 = para->start_x;
    int y0 = para->start_y;
    int innerW = para->width;
    int innerH = para->high;
    const char* title = para->title;
    int bg = para->bg_color;
    int fg = para->fg_color;
    int titleW = get_str_display_width(title, 9999);
    if (innerW < titleW)
        innerW = titleW;
    if (innerW % 2 != 0)
        innerW += 1;
    int itemTotal = count_menu_items(menu);
    if (itemTotal == 0)
    {
        draw_border(x0, y0, innerW, innerH, bg, fg);
        draw_title(x0 + 1, y0 + 1, innerW, title, bg, fg);
        return 0;
    }
    draw_border(x0, y0, innerW, innerH, bg, fg);
    draw_title(x0 + 1, y0 + 1, innerW, title, bg, fg);
    int selectIdx = 0;
    int viewTop = 0;
    int itemStartY = y0 + 2;
    while (true)
    {
        for (int i = 0; i < innerH; ++i)
        {
            int curItem = viewTop + i;
            int dx = x0 + 1;
            int dy = itemStartY + i;
            if (curItem >= itemTotal)
                draw_item(dx, dy, innerW, "", bg, fg);
            else if (curItem == selectIdx)
                draw_item(dx, dy, innerW, menu[curItem], fg, bg);
            else
                draw_item(dx, dy, innerW, menu[curItem], bg, fg);
        }
        int key = _getch();
        if (key == 0xE0 || key == 0)
        {
            key = _getch();
            if (key == 72) 
            {
                if (selectIdx > 0)
                {
                    selectIdx--;
                    if (selectIdx < viewTop)
                        viewTop--;
                }
            }
            else if (key == 80)
            {
                if (selectIdx < itemTotal - 1)
                {
                    selectIdx++;
                    if (selectIdx >= viewTop + innerH)
                        viewTop++;
                }
            }
        }
        else if (key == 13) 
        {
            int posY = itemStartY + (selectIdx - viewTop);
            draw_item(x0 + 1, posY, innerW, menu[selectIdx], bg, fg);
            break;
        }
    }
    return selectIdx + 1;
}
static int get_str_display_width(const char* str, int maxW)
{
    if (!str || *str == '\0') return 0;
    int w = 0;
    unsigned char ch;
    for (int i = 0; str[i] && w < maxW; i++)
    {
        ch = (unsigned char)str[i];
        if (ch >= 0xA1 && ch <= 0xFE)
        {
            if (str[i + 1] && w + 2 <= maxW)
            {
                w += 2;
                i++;
            }
            else
                break;
        }
        else
            w += 1;
    }
    return w;
}
static void draw_border(int x, int y, int innerW, int innerH, int bg, int fg)
{
    cct_setcolor(bg, fg);
    string lineMid;
    for (int i = 0; i < innerW; i++)
        lineMid += "©¤";
    cct_gotoxy(x, y);
    cout << "©°" << lineMid << "©´";
    for (int i = 1; i <= innerH; i++)
    {
        cct_gotoxy(x, y + i);
        cout << "©¦";
        cct_gotoxy(x + innerW + 1, y + i);
        cout << "©¦";
    }
    cct_gotoxy(x, y + innerH + 1);
    cout << "©¸" << lineMid << "©¼";
}
static void draw_title(int x, int y, int innerW, const char* title, int bg, int fg)
{
    cct_setcolor(bg, fg);
    if (!title || *title == '\0')
    {
        cct_gotoxy(x, y);
        for (int i = 0; i < innerW; i++) cout << ' ';
        return;
    }
    int tW = get_str_display_width(title, innerW);
    int pad = (innerW - tW) / 2;
    cct_gotoxy(x, y);
    for (int i = 0; i < pad; i++) cout << ' ';
    int curW = 0;
    unsigned char ch;
    for (int i = 0; title[i] && curW < innerW; i++)
    {
        ch = (unsigned char)title[i];
        if (ch >= 0xA1 && ch <= 0xFE)
        {
            if (title[i + 1] && curW + 2 <= innerW)
            {
                cout << title[i] << title[i + 1];
                curW += 2;
                i++;
            }
            else break;
        }
        else
        {
            cout << title[i];
            curW += 1;
        }
    }
    while (curW < innerW)
    {
        cout << ' ';
        curW++;
    }
}
static void draw_item(int x, int y, int innerW, const char* text, int bg, int fg)
{
    cct_setcolor(bg, fg);
    cct_gotoxy(x, y);
    if (!text || *text == '\0')
    {
        for (int i = 0; i < innerW; i++) cout << ' ';
        return;
    }
    int curW = 0;
    unsigned char ch;
    for (int i = 0; text[i] && curW < innerW; i++)
    {
        ch = (unsigned char)text[i];
        if (ch >= 0xA1 && ch <= 0xFE)
        {
            if (text[i + 1] && curW + 2 <= innerW)
            {
                cout << text[i] << text[i + 1];
                curW += 2;
                i++;
            }
            else break;
        }
        else
        {
            cout << text[i];
            curW += 1;
        }
    }
    while (curW < innerW)
    {
        cout << ' ';
        curW++;
    }
}
static int count_menu_items(const char menu[][MAX_ITEM_LEN])
{
    int cnt = 0;
    while (menu[cnt][0] != '\0') cnt++;
    return cnt;
}