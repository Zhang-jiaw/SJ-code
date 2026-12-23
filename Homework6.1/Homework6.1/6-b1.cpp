#include <iostream>
#include <cstring>
using namespace std;
int main() 
{
    cout << "请输入间隔含有若干正负数字的字符串" << endl;
    char str[256];
    cin.getline(str, 256);
    int nums[10] = { 0 }; 
    int count = 0;      
    char* p = str;      
    bool inNumber = false; 
    int currentNum = 0;     
    while (*p != '\0')
    {
        if (*p >= '0' && *p <= '9')
        {
            inNumber = true;
            currentNum = currentNum * 10 + (*p - '0');
        }
        else 
        {
            if (inNumber) 
            {
                if (count < 10) 
                {
                    *(nums + count) = currentNum;
                }
                count++;
                currentNum = 0;
                inNumber = false;
            }
        }
        p++; 
    }
    if (inNumber)
    {
        if (count < 10) 
        {
            *(nums + count) = currentNum;
        }
        count++;
    }
    cout << "共有" << count << "个整数" << endl;
    int outputCount = (count > 10) ? 10 : count;
    for (int i = 0; i < outputCount; i++) 
    {
        if (i > 0)
        {
            cout << " ";
        }
        cout << *(nums + i);
    }
    cout << endl;
    return 0;
}