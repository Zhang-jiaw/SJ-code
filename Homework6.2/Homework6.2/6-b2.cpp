#include <iostream>
#include <cstring>
using namespace std;
bool isPalindrome(char* str) 
{
    if (str == nullptr || *str == '\0') 
    {
        return true; 
    }
    char* pEnd = str;
    while (*pEnd != '\0') 
    {
        pEnd++;
    }
    pEnd--; 
    char* pStart = str;
    while (pStart < pEnd) 
    {
        if (*pStart != *pEnd) 
        {
            return false;
        }
        pStart++;
        pEnd--;
    }
    return true;
}
int main() 
{
    char str[81]; 
    cout << "请输入一个长度小于80的字符串（回文串）" << endl;
    fgets(str, 81, stdin);
    char* p = str;
    while (*p != '\0') 
    {
        if (*p == '\n')
        {
            *p = '\0';
            break;
        }
        p++;
    }
    if (isPalindrome(str))
    {
        cout << "yes" << endl;
    }
    else 
    {
        cout << "no" << endl;
    }
    return 0;
}