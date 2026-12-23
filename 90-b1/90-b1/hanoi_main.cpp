#include "hanoi.h"
int g_total_steps = 0; 
int g_disk_count[3] = { 0,0,0 };
int g_disk_stack[3][MAX_LAYER + 1] = { 0 }; 
int g_delay = 10; 
int g_n = 0;
char g_start = 0, g_target = 0;
int main()
{
    int choice;
    do 
    {
        show_menu();
        choice = select_menu();
        switch (choice) 
        {
        case 1: solve_basic(); break;
        case 2: solve_steps(); break;
        case 3: solve_graphic_3(); break;
        case 4: solve_graphic_4(); break;
        case 5: solve_graphic_5(); break;
        case 6: solve_graphic_6(); break;
        case 7: solve_graphic_7(); break;
        case 8: solve_graphic_8(); break;
        case 9: solve_graphic_9(); break;
        case 0: std::cout << "退出成功\n"; break;
        default: std::cout << "无效选项\n";
        }
        if (choice != 0) 
        {
            if (choice < 5 || choice > 9) 
            {
                int g_delay = 50;
                system("pause");
            }
        }
    } 
    while (choice != 0);
    return 0;
}
