#include <stdio.h>

void swap(int *a, int *b)
{
    *a = (*a) ^ (*b);
    *b = (*a) ^ (*b);
    *a = (*a) ^ (*b);
}

int main (void)
{
    int a = 52868, b = 25854;
    swap(&a, &b);
    printf("a = %d, b = %d", a, b);
    return 0;
}