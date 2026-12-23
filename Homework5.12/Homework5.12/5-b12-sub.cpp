#include "5-b12.h"
int tj_strlen(const char str[])
{
    int len = 0;
    while (str[len] != '\0') 
    {
        len++;
    }
    return len;
}
int tj_strcat(char s1[], const char s2[]) 
{
    int i = 0, j = 0;
    while (s1[i] != '\0')
    {
        i++;
    }
    while (s2[j] != '\0') 
    {
        s1[i] = s2[j];
        i++;
        j++;
    }
    s1[i] = '\0';
    return 0;
}
int tj_strncat(char s1[], const char s2[], const int len)
{
    int i = 0, j = 0;
    int s2_len = tj_strlen(s2);
    int copy_len = (len < s2_len) ? len : s2_len;
    while (s1[i] != '\0')
    {
        i++;
    }
    while (j < copy_len)
    {
        s1[i] = s2[j];
        i++;
        j++;
    }
    s1[i] = '\0';
    return 0;
}
int tj_strcpy(char s1[], const char s2[])
{
    int i = 0;
    while (s2[i] != '\0') 
    {
        s1[i] = s2[i];
        i++;
    }
    s1[i] = '\0';
    return 0;
}
int tj_strncpy(char s1[], const char s2[], const int len)
{
    int i = 0;
    int s2_len = tj_strlen(s2);
    int copy_len = (len < s2_len) ? len : s2_len;
    while (i < copy_len) 
    {
        s1[i] = s2[i];
        i++;
    }
    return 0;
}
int tj_strcmp(const char s1[], const char s2[])
{
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') 
    {
        if (s1[i] != s2[i]) 
        {
            return s1[i] - s2[i];
        }
        i++;
    }
    if (s1[i] != '\0' || s2[i] != '\0')
    {
        return s1[i] - s2[i];
    }
    return 0;
}
static char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z') 
    {
        return c + ('a' - 'A');
    }
    return c;
}
int tj_strcasecmp(const char s1[], const char s2[]) 
{
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0')
    {
        char c1 = to_lower(s1[i]);
        char c2 = to_lower(s2[i]);
        if (c1 != c2) 
        {
            return c1 - c2;
        }
        i++;
    }
    if (s1[i] != '\0' || s2[i] != '\0') 
    {
        char c1 = to_lower(s1[i]);
        char c2 = to_lower(s2[i]);
        return c1 - c2;
    }
    return 0;
}
int tj_strncmp(const char s1[], const char s2[], const int len) 
{
    int i = 0;
    while (i < len && s1[i] != '\0' && s2[i] != '\0')
    {
        if (s1[i] != s2[i])
        {
            return s1[i] - s2[i];
        }
        i++;
    }
    if (i < len) 
    {
        return s1[i] - s2[i];
    }
    return 0;
}
int tj_strcasencmp(const char s1[], const char s2[], const int len) 
{
    int i = 0;
    while (i < len && s1[i] != '\0' && s2[i] != '\0') 
    {
        char c1 = to_lower(s1[i]);
        char c2 = to_lower(s2[i]);
        if (c1 != c2)
        {
            return c1 - c2;
        }
        i++;
    }
    if (i < len) 
    {
        char c1 = to_lower(s1[i]);
        char c2 = to_lower(s2[i]);
        return c1 - c2;
    }
    return 0;
}
int tj_strupr(char str[]) 
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] >= 'a' && str[i] <= 'z') 
        {
            str[i] = str[i] - ('a' - 'A');
        }
        i++;
    }
    return 0;
}
int tj_strlwr(char str[]) 
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] >= 'A' && str[i] <= 'Z') 
        {
            str[i] = str[i] + ('a' - 'A');
        }
        i++;
    }
    return 0;
}
int tj_strchr(const char str[], const char ch) 
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == ch)
        {
            return i + 1;
        }
        i++;
    }
    return 0;
}
int tj_strstr(const char str[], const char substr[])
{
    int i = 0, j = 0;
    int str_len = tj_strlen(str);
    int sub_len = tj_strlen(substr);
    if (sub_len == 0) return 1;
    for (i = 0; i <= str_len - sub_len; i++) 
    {
        for (j = 0; j < sub_len; j++)
        {
            if (str[i + j] != substr[j]) 
            {
                break;
            }
        }
        if (j == sub_len)
        {
            return i + 1;
        }
    }
    return 0;
}
int tj_strrchr(const char str[], const char ch) 
{
    int len = tj_strlen(str);
    for (int i = len - 1; i >= 0; i--)
    {
        if (str[i] == ch) 
        {
            return i + 1;
        }
    }
    return 0;
}
int tj_strrstr(const char str[], const char substr[]) 
{
    int str_len = tj_strlen(str);
    int sub_len = tj_strlen(substr);
    if (sub_len == 0) return str_len;

    for (int i = str_len - sub_len; i >= 0; i--)
    {
        int j;
        for (j = 0; j < sub_len; j++) 
        {
            if (str[i + j] != substr[j]) 
            {
                break;
            }
        }
        if (j == sub_len) 
        {
            return i + 1;
        }
    }
    return 0;
}
int tj_strrev(char str[])
{
    int len = tj_strlen(str);
    int i = 0, j = len - 1;
    while (i < j)
    {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
    return 0;
}