#include <iostream>
#include <string>
#include <cstring>
using namespace std;
const int MAX_DEC_LEN = 40;
struct Decimal 
{
    int digits[MAX_DEC_LEN];
    Decimal()
    {
        memset(digits, 0, sizeof(digits));
    }
};
Decimal add(const Decimal& a, const Decimal& b) 
{
    Decimal res;
    int carry = 0;
    for (int i = MAX_DEC_LEN - 1; i >= 0; --i) 
    {
        int sum = a.digits[i] + b.digits[i] + carry;
        res.digits[i] = sum % 10;
        carry = sum / 10;
    }
    return res;
}
Decimal divideBy2(const Decimal& a) 
{
    Decimal res;
    int carry = 0;
    for (int i = 0; i < MAX_DEC_LEN; ++i)
    {
        int current = carry * 10 + a.digits[i];
        res.digits[i] = current / 2;
        carry = current % 2;
    }
    return res;
}
void printDecimal(const Decimal& d)
{
    int start = 0;
    while (start < MAX_DEC_LEN && d.digits[start] == 0)
        start++;
    if (start == MAX_DEC_LEN)
    {
        cout << "0";
        return;
    }
    cout << "0.";
    for (int i = start; i < MAX_DEC_LEN; ++i) 
    {
        cout << d.digits[i];
    }
    cout << endl;
}
void precomputePowers()
{
    cout << "===== 2^-1 ~ 2^-112 对应十进制小数 =====" << endl;
    Decimal current;
    current.digits[0] = 5;
    for (int i = 1; i <= 112; ++i) 
    {
        cout << "2^-" << i << " = ";
        printDecimal(current);
        current = divideBy2(current);
    }
    cout << "========================================" << endl;
}
Decimal binaryToDecimal(const string& bin)
{
    Decimal sum;
    Decimal current;
    current.digits[0] = 5;
    for (int i = 1; i < bin.size(); ++i)
    {
        if (bin[i] == '1')
        {
            sum = add(sum, current);
        }
        current = divideBy2(current);
    }
    return sum;
}
bool isValidInput(const string& s)
{
    if (s.empty() || s[0] != '.')
        return false;
    for (int i = 1; i < s.size(); ++i)
    {
        if (s[i] != '0' && s[i] != '1')
            return false;
    }
    return true;
}
int main()
{
    precomputePowers();
    string binStr;
    while (true)
    {
        cout << "\n请输入二进制纯小数（以.开头，仅含0/1）：";
        cin >> binStr;
        if (isValidInput(binStr))
        {
            if (binStr.size() > 113) 
            {
                binStr = binStr.substr(0, 113);
                cout << "输入超过112位，已截断为前112位：" << binStr << endl;
            }
            break;
        }
        else 
        {
            cout << "输入格式错误，请重新输入！" << endl;
        }
    }
    Decimal result = binaryToDecimal(binStr);
    cout << "转换后的十进制小数为：";
    printDecimal(result);
    return 0;
}