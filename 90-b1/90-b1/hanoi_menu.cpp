#include "hanoi.h"
void reset_console_color()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 7);
}
void show_menu() 
{
    reset_console_color();
    system("cls");
    std::cout << "--------------------------------\n";
    std::cout << "1. 基本解\n";
    std::cout << "2. 基本解(步数记录)\n";
    std::cout << "3. 内部数组显示(横向)\n";
    std::cout << "4. 内部数组显示(纵向+横向)\n";
    std::cout << "5. 图形解-预备-画三个圆柱\n";
    std::cout << "6. 图形解-预备-在起始柱上画n个盘子\n";
    std::cout << "7. 图形解-预备-第一次移动\n";
    std::cout << "8. 图形解-自动移动版本\n";
    std::cout << "9. 图形解-游戏版\n";
    std::cout << "0. 退出\n";
    std::cout << "--------------------------------\n";
    std::cout << "[请选择:] ";
}
int select_menu() 
{
    int x;
    std::cin >> x;
    return x;
}
void input_params(int& n, int& s, int& t) 
{
    std::cout << "请输入汉诺塔的层数(1-10):\n";
    std::cin >> n;
    while (n < 1 || n > 10)
    {
        std::cout << "输入无效，重输(1-10):\n";
        std::cin >> n;
    }
    char a, b;
    std::cout << "请输入起始柱(A-C):\n";
    std::cin >> a;
    std::cout << "请输入目标柱(A-C):\n";
    std::cin >> b;
    a = toupper(a);
    b = toupper(b);
    s = a - 'A';
    t = b - 'A';
}
void solve_basic() 
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_total_steps = 0;
    for (int i = 0; i < 3; i++) 
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; i--)
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    hanoi(n, s, t, m, 1);
}
void solve_steps() 
{
    int n, s, t;
    input_params(n, s, t);
    int m = 3 - s - t;
    g_total_steps = 0;
    for (int i = 0; i < 3; i++) 
        g_disk_count[i] = 0;
    for (int i = n; i >= 1; i--) 
    {
        g_disk_count[s]++;
        g_disk_stack[s][g_disk_count[s]] = i;
    }
    hanoi(n, s, t, m, 2);
    std::cout << "总步数：" << g_total_steps << std::endl;
}
void show_horizontal(int s, int t, int disk_num) 
{
    char ch[] = { 'A','B','C' };
    printf("第%2d步(%d#:%c-->%c) A:", g_total_steps, disk_num, ch[s], ch[t]);
    for (int i = g_disk_count[0]; i >= 1; i--)
        printf("%d ", g_disk_stack[0][i]);
    for (int i = g_disk_count[0]; i < MAX_LAYER; i++)
        printf("  ");
    printf("B:");
    for (int i = g_disk_count[1]; i >= 1; i--)
        printf("%d ", g_disk_stack[1][i]);
    for (int i = g_disk_count[1]; i < MAX_LAYER; i++)
        printf("  ");
    printf("C:");
    for (int i = g_disk_count[2]; i >= 1; i--)
        printf("%d ", g_disk_stack[2][i]);
    printf("\n");
}
void show_vertical_horizontal(int s, int t, int disk_num) 
{
    system("cls");
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    int n = g_n;
    char start = g_start;
    char target = g_target;
    const int BASE_Y = 20;
    COORD line = { 4, (SHORT)(BASE_Y + 1) };
    SetConsoleCursorPosition(h, line);
    std::cout << "----------------------------------------";
    COORD labelA = { 10, (SHORT)(BASE_Y + 2) };
    COORD labelB = { 25, (SHORT)(BASE_Y + 2) };
    COORD labelC = { 40, (SHORT)(BASE_Y + 2) };
    SetConsoleCursorPosition(h, labelA); std::cout << "A";
    SetConsoleCursorPosition(h, labelB); std::cout << "B";
    SetConsoleCursorPosition(h, labelC); std::cout << "C";
    for (int i = 1; i <= n; i++)
    {
        COORD posA = { 10, (SHORT)(BASE_Y - i + 1) };
        COORD posB = { 25, (SHORT)(BASE_Y - i + 1) };
        COORD posC = { 40, (SHORT)(BASE_Y - i + 1) };
        SetConsoleCursorPosition(h, posA); std::cout << " ";
        SetConsoleCursorPosition(h, posB); std::cout << " ";
        SetConsoleCursorPosition(h, posC); std::cout << " ";
        if (i <= g_disk_count[0]) 
        {
            SetConsoleCursorPosition(h, posA);
            std::cout << g_disk_stack[0][i];
        }
        if (i <= g_disk_count[1]) 
        {
            SetConsoleCursorPosition(h, posB);
            std::cout << g_disk_stack[1][i];
        }
        if (i <= g_disk_count[2]) 
        {
            SetConsoleCursorPosition(h, posC);
            std::cout << g_disk_stack[2][i];
        }
    }
    COORD info = { 0, (SHORT)(BASE_Y + 4) };
    SetConsoleCursorPosition(h, info);
    char ch[] = { 'A','B','C' };
    printf("第%2d步(%d#:%c-->%c) ", g_total_steps, disk_num, ch[s], ch[t]);
    printf("A:");
    for (int i = 1; i <= g_disk_count[0]; i++) printf("%d ", g_disk_stack[0][i]);
    for (int i = g_disk_count[0]; i < 10; i++) printf("  ");
    printf("B:");
    for (int i = 1; i <= g_disk_count[1]; i++) printf("%d ", g_disk_stack[1][i]);
    for (int i = g_disk_count[1]; i < 10; i++) printf("  ");
    printf("C:");
    for (int i = 1; i <= g_disk_count[2]; i++) printf("%d ", g_disk_stack[2][i]);
    COORD tip = { 0, (SHORT)(BASE_Y + 6) };
    SetConsoleCursorPosition(h, tip);
    printf("\n从 %c 移动到 %c，共 %d 层，延时设置为 %dms\n", start, target, n, g_delay > 0 ? g_delay : 0);
    if (g_delay == -1) 
    {
        system("pause");
    }
    else 
    {
        Sleep(g_delay);
    }
}
