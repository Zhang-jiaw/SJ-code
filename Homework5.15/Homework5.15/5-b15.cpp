#include <iostream>
#include <string>
using namespace std;
int main() 
{
    string str[3];
    int upper = 0, lower = 0, digit = 0, space = 0, other = 0;
    for (int i = 0; i < 3; i++) 
    {
        cout << "请输入第" << i + 1 << "行" << endl;
        getline(cin, str[i]);
    }
    for (int i = 0; i < 3; i++)
    {
        for (char ch : str[i]) 
        {
            if (ch >= 'A' && ch <= 'Z')
            {
                upper++;
            }
            else if (ch >= 'a' && ch <= 'z')
            {
                lower++;
            }
            else if (ch >= '0' && ch <= '9')
            {
                digit++;
            }
            else if (ch == ' ') 
            {
                space++;
            }
            else 
            {
                other++;
            }
        }
    }
    cout << "大写 : " << upper << endl;
    cout << "小写 : " << lower << endl;
    cout << "数字 : " << digit << endl;
    cout << "空格 : " << space << endl;
    cout << "其它 : " << other << endl;
    return 0;
}