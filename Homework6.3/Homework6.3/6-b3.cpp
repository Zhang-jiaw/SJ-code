#include <iostream>
#include <cstring>
using namespace std;
unsigned int binToDec(char* binStr) 
{
    unsigned int result = 0;
    char* p = binStr; 
    while (*p != '\0') 
    {
        result = result * 2 + (*p - '0');
        p++; 
    }
    return result;
}
int main() 
{
    char binStr[33]; 
    cout << "请输入一个0/1组成的字符串，长度不超过32" << endl;
    cin >> binStr;
    unsigned int decNum = binToDec(binStr);
    cout << decNum << endl;
    return 0;
}