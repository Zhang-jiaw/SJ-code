#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
const char chnstr[] = "ÁãÒ¼·¡ÈþËÁÎéÂ½Æâ°Æ¾Á";
char result[256];
const char* unit[] = { "·Ö", "½Ç", "Ôª", "Ê°", "°Û", "Çª", "Íò", "Ê°", "°Û", "Çª", "ÒÚ" };
void add(int num)
{
    strncat(result, &chnstr[num * 2], 2);
}
int main() 
{
    double money;
    printf("ÇëÊäÈë½ð¶î£º");
    if (scanf("%lf", &money) != 1) 
    {
        printf("ÊäÈë´íÎó£¡\n");
        return 1;
    }
    result[0] = '\0';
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
            strcat(result, unit[i]);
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
                strcat(result, unit[i]);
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
        strcat(result, "Ôª");
    }
    if (jiao == 0 && fen == 0)
    {
        strcat(result, "Õû");
    }
    else
    {
        if (jiao != 0) 
        {
            add(jiao);
            strcat(result, "½Ç");
        }
        if (fen != 0)
        {
            if (jiao == 0 && has_value)
            {
                add(0);
            }
            add(fen);
            strcat(result, "·Ö");
        }
    }
    printf("%s\n", result);
    return 0;
}
