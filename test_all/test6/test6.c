#include <stdio.h>
#include <string.h>

int main()
{
    char num[4];
    scanf("%s", num);//Ã·π© ‰»Î
    int num_size = strlen(num);
    int hundreds = num[num_size - 3] - '0';
    int tens = num[num_size - 2] - '0';
    int digits = num[num_size - 1] - '0';
    for(int i = 0; i < hundreds; i++){
        printf("B");
    }
    for(int i = 0; i < tens; i++){
        printf("S");
    }
    for(int i = 1; i < digits + 1; i++){
        printf("%d", i);
    }
    return 0;
}