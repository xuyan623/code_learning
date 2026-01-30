#include <stdio.h>

int max(int a, int b);

int main()
{
    int a, b, c = 0;
    scanf("%d%d", &a, &b);
    c = max(a, b);
    printf("max = %d\n", c);
}

int max(int a, int b)
{
    int z = (a > b) ? a : b;
    return z;
}