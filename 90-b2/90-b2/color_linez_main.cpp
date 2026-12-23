/* 空文件，给出的目的是为了防止把文件名弄错 */
#include "color_linez.h"
#include <iostream>   // cout/endl
using namespace std;  // 解决 cout/endl 未声明
int main()
{

	/* 这是一段用于验证cmd_console_tools.cpp版本是否正确的代码，判断正确的具体标准在作业文档中 */
	cct_showstr(1, 2, "请输出雪花的大小", COLOR_BLACK, COLOR_WHITE, 2);
	cout << endl << endl;
	cct_showstr(1, 4, "╔═══汉诺塔═══╗", COLOR_BLACK, COLOR_WHITE, 1);
	cct_showstr(1, 5, "╔═══汉诺塔 ═══╗", COLOR_WHITE, COLOR_BLACK, 1);
	cct_showstr(1, 6, "╔═══H汉诺塔 ═══╗", COLOR_RED, COLOR_HYELLOW, 1);

	cct_showstr(1, 8, "**╔═╦═╗中", COLOR_CYAN, COLOR_YELLOW, 1);
	cct_showstr(1, 9, "中║测║试║**", COLOR_HBLUE, COLOR_HPINK, 1);
	cct_showstr(1, 10, "**╠═╬═╣**", COLOR_YELLOW, COLOR_HGREEN, 1);
	cct_showstr(1, 11, "中║ab║12║中", COLOR_HPINK, COLOR_HCYAN, 1);
	cct_showstr(1, 12, "**╚═╩═╝中", COLOR_GREEN, COLOR_HBLUE, 1);

	/* 本函数位于 mine_sweeper_tools.cpp 中 */
	to_be_continued("请确认上面的输出没有乱码/字符相互重叠现象，如果有，说明cmd_console_tools.cpp不对");

	//给出后续的正常内容
    cct_setconsoleborder(80, 30);
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    while (true) {
        show_menu();
        char ch = menu_select();
        switch (ch) {
        case 'A': case 'a': menu_A(); break;
        case 'B': case 'b': menu_B(); break;
        case 'C': case 'c': menu_C(); break;
        case 'D': case 'd': menu_D(); break;
        case 'E': case 'e': menu_E(); break;
        case 'F': case 'f': menu_F(); break;
        case 'G': case 'g': menu_G(); break;
        case 'Q': case 'q': return 0;
        default: break;
        }
    }

	return 0;
}