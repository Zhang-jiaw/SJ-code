#include <iostream>
#include <cstdio>
#include <conio.h>
#include <time.h>
#include <windows.h>
using namespace std;
const int MAX_X = 69;  
const int MAX_Y = 17;  
void cct_cls(const HANDLE hout)
{
    COORD coord = { 0, 0 };
    CONSOLE_SCREEN_BUFFER_INFO binfo; 
    DWORD num;
    GetConsoleScreenBufferInfo(hout, &binfo);
    FillConsoleOutputCharacter(hout, (TCHAR)' ', binfo.dwSize.X * binfo.dwSize.Y, coord, &num);
    FillConsoleOutputAttribute(hout, binfo.wAttributes, binfo.dwSize.X * binfo.dwSize.Y, coord, &num);
    SetConsoleCursorPosition(hout, coord);
    return;
}
void cct_gotoxy(const HANDLE hout, const int X, const int Y)
{
    COORD coord;
    coord.X = X;
    coord.Y = Y;
    SetConsoleCursorPosition(hout, coord);
}
void cct_showch(const HANDLE hout, const int X, const int Y, const char ch)
{
    cct_gotoxy(hout, X, Y);
    putchar(ch);
}
void init_border(const HANDLE hout)
{
    int i;
    cct_gotoxy(hout, 0, 0); 
    cout << "*********************************************************************" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*                                                                   *" << endl;
    cout << "*********************************************************************" << endl;
    for (i = 0; i < 20; i++)
        cct_showch(hout, rand() % MAX_X + 1, rand() % MAX_Y + 1, 'A' + rand() % 26);

    return;
}
int menu()
{
    int choice = -1;
    system("cls"); 
    cout << "1. 用I、J、K、L键控制上下左右（大小写均可，边界停止）" << endl;
    cout << "2. 用I、J、K、L键控制上下左右（大小写均可，边界回绕）" << endl;
    cout << "3. 用箭头键控制上下左右（边界停止）" << endl;
    cout << "4. 用箭头键控制上下左右（边界回绕）" << endl;
    cout << "0. 退出" << endl;
    cout << "[请选择0-4]：";
    while (true)
    {
        char ch = _getch(); 
        if (ch >= '0' && ch <= '4')
        {
            choice = ch - '0';
            break;
        }
    }
    return choice;
}
void move_by_ijkl(const HANDLE hout, bool wrap)
{
    int x = MAX_X / 2; 
    int y = MAX_Y / 2;
    char key;
    bool running = true;
    cct_gotoxy(hout, x, y);

    while (running)
    {
        key = _getch();
        int newX = x;
        int newY = y;
        if (key >= 'a' && key <= 'z')
            key -= 32;
        switch (key)
        {
        case 'I': 
            newY--;
            break;
        case 'K': 
            newY++;
            break;
        case 'J': 
            newX--;
            break;
        case 'L': 
            newX++;
            break;
        case ' ': 
            cct_showch(hout, x, y, ' ');
            continue; 
        case 'Q': 
        case 'q':
            running = false;
            break;
        default:
            continue;
        }
        if (!running) break;
        if (!wrap) 
        {
            if (newX >= 1 && newX <= MAX_X && newY >= 1 && newY <= MAX_Y)
            {
                x = newX;
                y = newY;
                cct_gotoxy(hout, x, y);
            }
        }
        else 
        {
            if (newX < 1) newX = MAX_X;
            if (newX > MAX_X) newX = 1;
            if (newY < 1) newY = MAX_Y;
            if (newY > MAX_Y) newY = 1;
            x = newX;
            y = newY;
            cct_gotoxy(hout, x, y);
        }
    }
    cct_gotoxy(hout, 0, MAX_Y + 5);
    cout << "游戏结束，按回车键返回菜单." << endl;
    while (_getch() != '\r');
}
void move_by_arrow(const HANDLE hout, bool wrap)
{
    int x = MAX_X / 2;
    int y = MAX_Y / 2;
    int key;
    bool running = true;
    cct_gotoxy(hout, x, y);
    while (running)
    {
        key = _getch();
        if (key == 0xE0 || key == 0) 
        {
            key = _getch();
            int newX = x;
            int newY = y;
            switch (key)
            {
            case 72: 
                newY--;
                break;
            case 80: 
                newY++;
                break;
            case 75: 
                newX--;
                break;
            case 77: 
                newX++;
                break;
            default:
                continue;
            }
            if (!wrap) 
            {
                if (newX >= 1 && newX <= MAX_X && newY >= 1 && newY <= MAX_Y)
                {
                    x = newX;
                    y = newY;
                    cct_gotoxy(hout, x, y);
                }
            }
            else 
            {
                if (newX < 1) newX = MAX_X;
                if (newX > MAX_X) newX = 1;
                if (newY < 1) newY = MAX_Y;
                if (newY > MAX_Y) newY = 1;
                x = newX;
                y = newY;
                cct_gotoxy(hout, x, y);
            }
        }
        else
        {
            if (key == ' ' && key != 0xE0) 
            {
                cct_showch(hout, x, y, ' ');
            }
            else if (key == 'Q' || key == 'q') 
            {
                running = false;
            }
        }
    }
    cct_gotoxy(hout, 0, MAX_Y + 5);
    cout << "游戏结束，按回车键返回菜单." << endl;
    while (_getch() != '\r');
}
int main()
{
    const HANDLE hout = GetStdHandle(STD_OUTPUT_HANDLE); 
    srand((unsigned int)(time(0)));
    int choice;
    while (true)
    {
        choice = menu();
        if (choice == 0) break;
        cct_cls(hout);
        init_border(hout);
        switch (choice)
        {
        case 1:
            move_by_ijkl(hout, false); 
            break;
        case 2:
            move_by_ijkl(hout, true);  
            break;
        case 3:
            move_by_arrow(hout, false); 
            break;
        case 4:
            move_by_arrow(hout, true);  
            break;
        }
    }
    return 0;
}