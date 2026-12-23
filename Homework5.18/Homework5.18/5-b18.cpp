/*2552743 马天阳 2551447 许竣宁 2551436 于子轩 2550911 甘锦辉 2550319 郑仁浩  2553032 汤佳铭 2550912 杜烁*/
#include <iostream>
#include <string>
#include <limits>
using namespace std;
const string validSymbols = "!@#$%^&*-_=+,.?";
bool isUpper(char c) { return c >= 'A' && c <= 'Z'; }
bool isLower(char c) { return c >= 'a' && c <= 'z'; }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isOther(char c) { return validSymbols.find(c) != string::npos; }
int main()
{
    string line;
    getline(cin, line);
    int len, minUpper, minLower, minDigit, minOther;
    if (!(cin >> len >> minUpper >> minLower >> minDigit >> minOther))
    {
        cout << "错误" << endl;
        return 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    bool allPass = true;
    for (int i = 0; i < 10; ++i)
    {
        if (!getline(cin, line))
        {
            allPass = false;
            break;
        }
        if (line.size() != len) 
        {
            allPass = false;
            break;
        }
        int cntUpper = 0, cntLower = 0, cntDigit = 0, cntOther = 0;
        for (char c : line) 
        {
            if (isUpper(c)) cntUpper++;
            else if (isLower(c)) cntLower++;
            else if (isDigit(c)) cntDigit++;
            else if (isOther(c)) cntOther++;
            else 
            {
                allPass = false;
                break;
            }
        }
        if (!allPass) break;
        if (cntUpper < minUpper ||
            cntLower < minLower ||
            cntDigit < minDigit ||
            cntOther < minOther) 
        {
            allPass = false;
            break;
        }
        if (cntUpper + cntLower + cntDigit + cntOther != len) {
            allPass = false;
            break;
        }
    }
    if (allPass) 
    {
        cout << "正确" << endl;
    }
    else 
    {
        cout << "错误" << endl;
    }
    return 0;
}