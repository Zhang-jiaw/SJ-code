#include <iostream>
#include <string>
#include <cmath>
using namespace std;
const char chnstr[] = "ÁãÒ¼·¡ÈþËÁÎéÂ½Æâ°Æ¾Á";
string result;
const char* unit[] = { "·Ö", "½Ç", "Ôª", "Ê°", "°Û", "Çª", "Íò", "Ê°", "°Û", "Çª", "ÒÚ" };
void add(int num)
{
    result += chnstr[num * 2];
    result += chnstr[num * 2 + 1];
}
int main() 
{
    double money;
    cout << "ÇëÊäÈë½ð¶î£º";
    cin >> money;
    result = "";
    long long total_fen = (long long)(money * 100 + 0.5);
    int fen = total_fen % 10;
    int jiao = (total_fen / 10) % 10;
    long long yuan = total_fen / 100;
    int digits[11] = { 0 };
    digits[0] = fen;
    digits[1] = jiao;
    long long tmp = yuan;
    for (int i = 2; i < 11; i++) 
    {
        digits[i] = tmp % 10;
        tmp /= 10;
    }
    int has_value = 0;  
    int need_zero = 0;  
    for (int i = 10; i >= 2; i--)
    {
        int d = digits[i];
        if (d != 0) 
        {
            if (need_zero) 
            {
                add(0);
                need_zero = 0;
            }
            add(d);
            result += unit[i];
            has_value = 1;
        }
        else 
        {
            if ((i == 6 || i == 10) && has_value) 
            {
                if (need_zero) 
                {
                    add(0);
                    need_zero = 0;
                }
                result += unit[i];
            }
            if (has_value) 
            {
                need_zero = 1;
            }
        }
    }
    if (!has_value) 
    {
        add(0);
        result += "Ôª";
    }
    if (jiao == 0 && fen == 0)
    {
        result += "Õû";
    }
    else 
    {
        if (jiao != 0) 
        {
            add(jiao);
            result += "½Ç";
        }
        if (fen != 0) 
        {
            if (jiao == 0 && has_value) 
            {
                add(0);
            }
            add(fen);
            result += "·Ö";
        }
    }
    cout << result << endl;
    return 0;
}
