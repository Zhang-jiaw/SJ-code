#include <iostream>
using namespace std;
int main() 
{
    cout << "ÇëÊäÈë[0-100ÒÚ)Ö®¼äµÄÊý×Ö:" << endl;
    double money;
    cin >> money;
    long long total = (long long)(money * 100 + 0.5);
    long long a = total / 100;
    int b = total % 100;
    int jiao = b / 10;
    int fen = b % 10;
    cout << "´óÐ´½á¹ûÊÇ:" << endl;
    string res;
    if (a == 0) 
    {
        res = "Áã";
    }
    else 
    {
        long long n = a;
        int yi = n / 100000000;
        n = n % 100000000;
        int wan = n / 10000;
        n = n % 10000;
        int ge = n;
        bool Zero = false; 
        if (yi > 0) 
        {
            if (yi == 1) 
                res += "Ò¼";
            else if (yi == 2)
                res += "·¡";
            else if (yi == 3) 
                res += "Èþ";
            else if (yi == 4) 
                res += "ËÁ";
            else if (yi == 5) 
                res += "Îé";
            else if (yi == 6) 
                res += "Â½";
            else if (yi == 7) 
                res += "Æâ";
            else if (yi == 8) 
                res += "°Æ";
            else if (yi == 9) 
                res += "¾Á";
            res += "ÒÚ";
            Zero = true;
        }
        int qw = wan / 1000;
        int bw = (wan / 100) % 10;
        int sw = (wan / 10) % 10;
        int w = wan % 10;
        if (qw > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (qw == 1) 
                res += "Ò¼Çª";
            else if (qw == 2) 
                res += "·¡Çª";
            else if (qw == 3) 
                res += "ÈþÇª";
            else if (qw == 4) 
                res += "ËÁÇª";
            else if (qw == 5) 
                res += "ÎéÇª";
            else if (qw == 6) 
                res += "Â½Çª";
            else if (qw == 7) 
                res += "ÆâÇª";
            else if (qw == 8) 
                res += "°ÆÇª";
            else if (qw == 9) 
                res += "¾ÁÇª";
            Zero = true;
        }
        if (bw > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (bw == 1) 
                res += "Ò¼°Û";
            else if (bw == 2) 
                res += "·¡°Û";
            else if (bw == 3) 
                res += "Èþ°Û";
            else if (bw == 4) 
                res += "ËÁ°Û";
            else if (bw == 5) 
                res += "Îé°Û";
            else if (bw == 6) 
                res += "Â½°Û";
            else if (bw == 7) 
                res += "Æâ°Û";
            else if (bw == 8) 
                res += "°Æ°Û";
            else if (bw == 9) 
                res += "¾Á°Û";
            Zero = true;
        }
        if (sw > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (sw == 1) 
                res += "Ò¼Ê°";
            else if (sw == 2) 
                res += "·¡Ê°";
            else if (sw == 3) 
                res += "ÈþÊ°";
            else if (sw == 4) 
                res += "ËÁÊ°";
            else if (sw == 5) 
                res += "ÎéÊ°";
            else if (sw == 6) 
                res += "Â½Ê°";
            else if (sw == 7) 
                res += "ÆâÊ°";
            else if (sw == 8) 
                res += "°ÆÊ°";
            else if (sw == 9) 
                res += "¾ÁÊ°";
            Zero = true;
        }
        if (w > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (w == 1) 
                res += "Ò¼";
            else if (w == 2) 
                res += "·¡";
            else if (w == 3) 
                res += "Èþ";
            else if (w == 4) 
                res += "ËÁ";
            else if (w == 5) 
                res += "Îé";
            else if (w == 6) 
                res += "Â½";
            else if (w == 7) 
                res += "Æâ";
            else if (w == 8) 
                res += "°Æ";
            else if (w == 9) 
                res += "¾Á";
            Zero = true;
        }
        if (wan > 0) {
            res += "Íò";
            Zero = true;
        }
        int q = ge / 1000;
        int b = (ge / 100) % 10;
        int s = (ge / 10) % 10;
        int g = ge % 10;
        if (q > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (q == 1) 
                res += "Ò¼Çª";
            else if (q == 2) 
                res += "·¡Çª";
            else if (q == 3) 
                res += "ÈþÇª";
            else if (q == 4) 
                res += "ËÁÇª";
            else if (q == 5) 
                res += "ÎéÇª";
            else if (q == 6)
                res += "Â½Çª";
            else if (q == 7) 
                res += "ÆâÇª";
            else if (q == 8)
                res += "°ÆÇª";
            else if (q == 9) 
                res += "¾ÁÇª";
            Zero = true;
        }
        if (b > 0) 
        {
            if (Zero)
                res += "Áã";
            if (b == 1) 
                res += "Ò¼°Û";
            else if (b == 2) 
                res += "·¡°Û";
            else if (b == 3) 
                res += "Èþ°Û";
            else if (b == 4) 
                res += "ËÁ°Û";
            else if (b == 5) 
                res += "Îé°Û";
            else if (b == 6) 
                res += "Â½°Û";
            else if (b == 7) 
                res += "Æâ°Û";
            else if (b == 8) 
                res += "°Æ°Û";
            else if (b == 9) 
                res += "¾Á°Û";
            Zero = true;
        }
        if (s > 0) 
        {
            if (Zero)
                res += "Áã";
            if (s == 1) 
                res += "Ò¼Ê°";
            else if (s == 2) 
                res += "·¡Ê°";
            else if (s == 3) 
                res += "ÈþÊ°";
            else if (s == 4) 
                res += "ËÁÊ°";
            else if (s == 5) 
                res += "ÎéÊ°";
            else if (s == 6) 
                res += "Â½Ê°";
            else if (s == 7) 
                res += "ÆâÊ°";
            else if (s == 8) 
                res += "°ÆÊ°";
            else if (s == 9) 
                res += "¾ÁÊ°";
            Zero = true;
        }
        if (g > 0) 
        {
            if (Zero) 
                res += "Áã";
            if (g == 1) 
                res += "Ò¼";
            else if (g == 2) 
                res += "·¡";
            else if (g == 3) 
                res += "Èþ";
            else if (g == 4) 
                res += "ËÁ";
            else if (g == 5) 
                res += "Îé";
            else if (g == 6) 
                res += "Â½";
            else if (g == 7) 
                res += "Æâ";
            else if (g == 8) 
                res += "°Æ";
            else if (g == 9) 
                res += "¾Á";
        }
    }
    res += "Ô²";
    if (b == 0) 
    {
        res += "Õû";
    }
    else
    {
        if (jiao > 0) 
        {
            if (jiao == 1) 
                res += "Ò¼½Ç";
            else if (jiao == 2) 
                res += "·¡½Ç";
            else if (jiao == 3) 
                res += "Èþ½Ç";
            else if (jiao == 4) 
                res += "ËÁ½Ç";
            else if (jiao == 5) 
                res += "Îé½Ç";
            else if (jiao == 6) 
                res += "Â½½Ç";
            else if (jiao == 7) 
                res += "Æâ½Ç";
            else if (jiao == 8) 
                res += "°Æ½Ç";
            else if (jiao == 9) 
                res += "¾Á½Ç";
        }
        else if (fen > 0) 
        {
            res += "Áã";
        }
        if (fen > 0) 
        {
            if (fen == 1) 
                res += "Ò¼·Ö";
            else if (fen == 2) 
                res += "·¡·Ö";
            else if (fen == 3) 
                res += "Èþ·Ö";
            else if (fen == 4) 
                res += "ËÁ·Ö";
            else if (fen == 5) 
                res += "Îé·Ö";
            else if (fen == 6) 
                res += "Â½·Ö";
            else if (fen == 7) 
                res += "Æâ·Ö";
            else if (fen == 8) 
                res += "°Æ·Ö";
            else if (fen == 9) 
                res += "¾Á·Ö";
        }
    }
    cout << res << endl;
    return 0;
}