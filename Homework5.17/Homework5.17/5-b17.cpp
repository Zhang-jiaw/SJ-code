#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;
const string other = "!@#$%^&*-_=+,.?";
char getUpper() 
{
    return 'A' + rand() % 26;
}
char getLower() 
{
    return 'a' + rand() % 26;
}
char getDigit() 
{
    return '0' + rand() % 10;
}
char getOther() 
{
    return other[rand() % other.size()];
}
void shuffle(string& s) 
{
    int n = s.size();
    for (int i = n - 1; i > 0; --i) 
    {
        int j = rand() % (i + 1);
        swap(s[i], s[j]);
    }
}
int main() 
{
    srand((unsigned)time(NULL));
    int len, upper, lower, digit, otherCnt;
    cout << "请输入密码长度(12-16)， 大写字母个数(≥2)， 小写字母个数(≥2)， 数字个数(≥2)， 其它符号个数(≥2)" << endl;
    if (!(cin >> len >> upper >> lower >> digit >> otherCnt)) 
    {
        cout << "输入非法" << endl;
        return 1;
    }
    if (len < 12 || len > 16) 
    {
        cout << "密码长度[" << len << "]不正确" << endl;
        return 1;
    }
    if (upper < 2 || upper > len)
    {
        cout << "大写字母个数[" << upper << "]不正确" << endl;
        return 1;
    }
    if (lower < 2 || lower > len) 
    {
        cout << "小写字母个数[" << lower << "]不正确" << endl;
        return 1;
    }
    if (digit < 2 || digit > len)
    {
        cout << "数字个数[" << digit << "]不正确" << endl;
        return 1;
    }
    if (otherCnt < 2 || otherCnt > len)
    {
        cout << "其它符号个数[" << otherCnt << "]不正确" << endl;
        return 1;
    }
    int total = upper + lower + digit + otherCnt;
    if (total > len) 
    {
        cout << "所有字符类型之和[" << upper << "+" << lower << "+" << digit << "+" << otherCnt << "]大于总密码长度[" << len << "]" << endl;
        return 1;
    }
    cout << len << " " << upper << " " << lower << " " << digit << " " << otherCnt << endl;
    for (int k = 0; k < 10; ++k) 
    {
        string pwd;
        for (int i = 0; i < upper; ++i) pwd += getUpper();
        for (int i = 0; i < lower; ++i) pwd += getLower();
        for (int i = 0; i < digit; ++i) pwd += getDigit();
        for (int i = 0; i < otherCnt; ++i) pwd += getOther();
        while (pwd.size() < len)
        {
            int t = rand() % 4;
            if (t == 0) pwd += getUpper();
            else if (t == 1) pwd += getLower();
            else if (t == 2) pwd += getDigit();
            else pwd += getOther();
        }
        shuffle(pwd);
        cout << pwd << endl;
    }
    return 0;
}