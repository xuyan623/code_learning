#include <stdio.h>

int main()
{
    int num = 1;
    for(int i = 0; i < 9; i++){
        num = num + 1;
        num *= 2;
    }
    printf("%d\n", num);
}