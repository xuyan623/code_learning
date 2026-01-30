#include <stdio.h>

int main()
{
    int N = 0;
    int amount = 0;
    scanf("%d", &N);
    search_num(N, &amount);
    printf("%d", amount);
    return 0;
}

//i代表被检数，j代表素数个数，n代表逐检数,w代表判断数
void search_num(int N, int *amount)
{
    int zisubiao[10000];
    for(int i = 2; i <= N; i++){
        int w = 0;
        for(int n = 2; n * n <= i; n++){
            if(w != 0){
                break;
            }
            if(i % n == 0){
                w++;
            }
        }
        if(w == 0){
            zisubiao[j] = i;
            j++;
        }
    }
    
}