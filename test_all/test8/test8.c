#include <stdio.h>

int main()
{
    int N = 0;
    int M = 0;
    scanf("%d %d", &N, &M);//得到数组元素数量和移动距离
    int A[N + 1];
    int f = 0;
    for (size_t i = 0; i < N; i++)//获取数组
    {
        scanf("%d", A[i]);
    }
    if(N % 2 == 0){
        f = N/2 - 1;
        for (size_t i = 0; i < f; i =  i + 2){
            int a1 = A[i];
            int a2 = A[i + 1];
            
        }
    }else{
        f = (N + 1)/2;
    }
}