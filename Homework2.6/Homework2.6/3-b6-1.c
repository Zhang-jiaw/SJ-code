#include <stdio.h>
int testmain() 
{
    printf("ÇëÊäÈë[0-100ÒÚ)Ö®¼äµÄÊý×Ö:\n");
    double money;
    scanf_s("%lf", &money);
    long long total = (long long)(money * 100 + 0.5);
    long long a = total / 100;
    int b = total % 100;
    int jiao = b / 10;
    int fen = b % 10;
    printf("´óÐ´½á¹ûÊÇ:\n");
    if (a == 0) 
    {
        printf("Áã");
    }
    else 
    {
        long long n = a;
        int yi = n / 100000000;
        n = n % 100000000;
        int wan = n / 10000;
        n = n % 10000;
        int ge = n;
        int Zero = 0;
        if (yi > 0) 
        {
            if (yi == 1) 
                printf("Ò¼");
            else if (yi == 2) 
                printf("·¡");
            else if (yi == 3) 
                printf("Èþ");
            else if (yi == 4) 
                printf("ËÁ");
            else if (yi == 5) 
                printf("Îé");
            else if (yi == 6)
                printf("Â½");
            else if (yi == 7) 
                printf("Æâ");
            else if (yi == 8) 
                printf("°Æ");
            else if (yi == 9) 
                printf("¾Á");
            printf("ÒÚ");
            Zero = 1;
        }
        int qw = wan / 1000;
        int bw = (wan / 100) % 10;
        int sw = (wan / 10) % 10;
        int w = wan % 10;
        if (qw > 0)
        {
            if (Zero) 
                printf("Áã");
            if (qw == 1) 
                printf("Ò¼Çª");
            else if (qw == 2)
                printf("·¡Çª");
            else if (qw == 3) 
                printf("ÈþÇª");
            else if (qw == 4) 
                printf("ËÁÇª");
            else if (qw == 5)
                printf("ÎéÇª");
            else if (qw == 6) 
                printf("Â½Çª");
            else if (qw == 7) 
                printf("ÆâÇª");
            else if (qw == 8) 
                printf("°ÆÇª");
            else if (qw == 9) 
                printf("¾ÁÇª");
            Zero = 1;
        }
        if (bw > 0) 
        {
            if (Zero) 
                printf("Áã");
            if (bw == 1) 
                printf("Ò¼°Û");
            else if (bw == 2) 
                printf("·¡°Û");
            else if (bw == 3) 
                printf("Èþ°Û");
            else if (bw == 4) 
                printf("ËÁ°Û");
            else if (bw == 5) 
                printf("Îé°Û");
            else if (bw == 6) 
                printf("Â½°Û");
            else if (bw == 7)
                printf("Æâ°Û");
            else if (bw == 8) 
                printf("°Æ°Û");
            else if (bw == 9) 
                printf("¾Á°Û");
            Zero = 1;
        }
        if (sw > 0) 
        {
            if (Zero) 
                printf("Áã");
            if (sw == 1) 
                printf("Ò¼Ê°");
            else if (sw == 2)
                printf("·¡Ê°");
            else if (sw == 3)
                printf("ÈþÊ°");
            else if (sw == 4)
                printf("ËÁÊ°");
            else if (sw == 5) 
                printf("ÎéÊ°");
            else if (sw == 6)
                printf("Â½Ê°");
            else if (sw == 7)
                printf("ÆâÊ°");
            else if (sw == 8)
                printf("°ÆÊ°");
            else if (sw == 9)
                printf("¾ÁÊ°");
            Zero = 1;
        }
        if (w > 0) 
        {
            if (Zero)
                printf("Áã");
            if (w == 1) 
                printf("Ò¼");
            else if (w == 2) 
                printf("·¡");
            else if (w == 3) 
                printf("Èþ");
            else if (w == 4) 
                printf("ËÁ");
            else if (w == 5) 
                printf("Îé");
            else if (w == 6) 
                printf("Â½");
            else if (w == 7) 
                printf("Æâ");
            else if (w == 8) 
                printf("°Æ");
            else if (w == 9)
                printf("¾Á");
            Zero = 1;
        }
        if (wan > 0)
        {
            printf("Íò");
            Zero = 1;
        }
        int q = ge / 1000;
        int b = (ge / 100) % 10;
        int s = (ge / 10) % 10;
        int g = ge % 10;
        if (q > 0)
        {
            if (Zero)
                printf("Áã");
            if (q == 1)
                printf("Ò¼Çª");
            else if (q == 2) 
                printf("·¡Çª");
            else if (q == 3)
                printf("ÈþÇª");
            else if (q == 4)
                printf("ËÁÇª");
            else if (q == 5)
                printf("ÎéÇª");
            else if (q == 6) 
                printf("Â½Çª");
            else if (q == 7)
                printf("ÆâÇª");
            else if (q == 8)
                printf("°ÆÇª");
            else if (q == 9)
                printf("¾ÁÇª");
            Zero = 1;
        }
        if (b > 0) 
        {
            if (Zero) 
                printf("Áã");
            if (b == 1)
                printf("Ò¼°Û");
            else if (b == 2)
                printf("·¡°Û");
            else if (b == 3)
                printf("Èþ°Û");
            else if (b == 4) 
                printf("ËÁ°Û");
            else if (b == 5)
                printf("Îé°Û");
            else if (b == 6) 
                printf("Â½°Û");
            else if (b == 7)
                printf("Æâ°Û");
            else if (b == 8)
                printf("°Æ°Û");
            else if (b == 9)
                printf("¾Á°Û");
            Zero = 1;
        }
        if (s > 0)
        {
            if (Zero) 
                printf("Áã");
            if (s == 1) 
                printf("Ò¼Ê°");
            else if (s == 2) 
                printf("·¡Ê°");
            else if (s == 3) 
                printf("ÈþÊ°");
            else if (s == 4)
                printf("ËÁÊ°");
            else if (s == 5) 
                printf("ÎéÊ°");
            else if (s == 6) 
                printf("Â½Ê°");
            else if (s == 7) 
                printf("ÆâÊ°");
            else if (s == 8) 
                printf("°ÆÊ°");
            else if (s == 9) 
                printf("¾ÁÊ°");
            Zero = 1;
        }
        if (g > 0) 
        {
            if (Zero) 
                printf("Áã");
            if (g == 1) 
                printf("Ò¼");
            else if (g == 2)
                printf("·¡");
            else if (g == 3) 
                printf("Èþ");
            else if (g == 4) 
                printf("ËÁ");
            else if (g == 5) 
                printf("Îé");
            else if (g == 6) 
                printf("Â½");
            else if (g == 7) 
                printf("Æâ");
            else if (g == 8) 
                printf("°Æ");
            else if (g == 9)
                printf("¾Á");
        }
     } 
    printf("Ô²");
    if (b == 0)
    {
        printf("Õû");
    }
    else 
    {
        if (jiao > 0) 
        {
            if (jiao == 1)
                printf("Ò¼½Ç");
            else if (jiao == 2) 
                printf("·¡½Ç");
            else if (jiao == 3) 
                printf("Èþ½Ç");
            else if (jiao == 4) 
                printf("ËÁ½Ç");
            else if (jiao == 5) 
                printf("Îé½Ç");
            else if (jiao == 6) 
                printf("Â½½Ç");
            else if (jiao == 7)
                printf("Æâ½Ç");
            else if (jiao == 8) 
                printf("°Æ½Ç");
            else if (jiao == 9) 
                printf("¾Á½Ç");
        }
        else if (fen > 0) 
        {
            printf("Áã");
        }
        if (fen > 0) 
        {
            if (fen == 1) 
                printf("Ò¼·Ö");
            else if (fen == 2) 
                printf("·¡·Ö");
            else if (fen == 3) 
                printf("Èþ·Ö");
            else if (fen == 4) 
                printf("ËÁ·Ö");
            else if (fen == 5) 
                printf("Îé·Ö");
            else if (fen == 6) 
                printf("Â½·Ö");
            else if (fen == 7) 
                printf("Æâ·Ö");
            else if (fen == 8) 
                printf("°Æ·Ö");
            else if (fen == 9) 
                printf("¾Á·Ö");
        }
    }
    printf("\n");
    return 0;
}