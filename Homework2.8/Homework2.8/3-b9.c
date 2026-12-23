#include <stdio.h>
int main() 
{
    for (int i = 1; i <= 9; i++) 
    {
        for (int j = 1; j <= i; j++) 
        {
            int ji = j * i;
            printf("%d x %d = %d", j, i, ji);
            if (ji < 10)
                printf("   ");
            else
                printf("  ");
        }
        printf("\n");
    }
    return 0;
}