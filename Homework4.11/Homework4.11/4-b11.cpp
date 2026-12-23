#include <iostream>
#include <cstdio>
using namespace std;
void print1(int n) {
    if (n <= 0) return;
    cout << " ";
    print1(n - 1);
}
void print2(char c) {
    if (c < 'A') return;
    print2(c - 1);
    cout << c;
}
void print3(char c) {
    if (c < 'A') return;
    cout << c;
    print3(c - 1);
}
void print4(int row, int maxRow) {
    char current = 'A' + row;
    print1(maxRow - row); 
    print2(current);
    print3(current - 1);
    cout << endl;
}
void print5(int n) {
    if (n <= 0) {
        cout << endl;
        return;
    }
    cout << "=";
    print5(n - 1);
}
void print6(char end_ch, int row) {
    int maxRow = end_ch - 'A';
    if (row > maxRow) return;
    print4(row, maxRow);
    print6(end_ch, row + 1); 
}
void print7(char end_ch, int row) {
    int maxRow = end_ch - 'A';
    if (row < 0) return; 
    print4(row, maxRow);
    print7(end_ch, row - 1); 
}
void print8(char end_ch, int row) {
    int maxRow = end_ch - 'A';
    if (row < 0) return;
    print4(row, maxRow);
    print8(end_ch, row - 1);
}
int main()
{
    char end_ch;
    cout << "ÇëÊäÈë½áÊø×Ö·û(A~Z)" << endl;
    end_ch = getchar();
    if (end_ch < 'A' || end_ch > 'Z') {
        cout << "½áÊø×Ö·û²»ÊÇ´óÐ´×ÖÄ¸" << endl;
        return -1;
    }
    int maxWidth = 2 * (end_ch - 'A') + 1;
    print5(maxWidth);
    cout << "ÕýÈý½Ç×ÖÄ¸Ëþ(" << end_ch << "->A)" << endl;
    print5(maxWidth);
    print6(end_ch, 0); 
    cout << endl;
    print5(maxWidth);
    cout << "µ¹Èý½Ç×ÖÄ¸Ëþ(" << end_ch << "->A)" << endl;
    print5(maxWidth);
    print7(end_ch, end_ch - 'A'); 
    cout << endl;
    print5(maxWidth);
    cout << "ÁâÐÎ(" << end_ch << "->A)" << endl;
    print5(maxWidth);
    print6(end_ch, 0);    
    print8(end_ch, end_ch - 'A' - 1); 
    cout << endl;
    return 0;
}