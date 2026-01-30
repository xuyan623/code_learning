#include <stdio.h>

int main()
{
    int F[16];
    F[0] = 1;
    F[1] = 1;
    for(int i = 0; i < 15; i++){
        F[i + 2] = F[i] + F[i + 1];
    }
    for(int i = 0; i < 15; i++){
        printf("%d ", F[i]);
        if((i + 1) % 5 == 0){
            printf("\n");
        }
    }
    return 0;
}