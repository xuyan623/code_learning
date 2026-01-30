#include <stdio.h>

int main() {
    // int temp = 20;
    // while(temp < 30){
    //     printf("当前温度%d\n", temp);
    //     temp ++;
    // }
    // printf("停止加热，当前温度已到达 %d\n", temp);
    int temp = 0;
    for(temp = 20; temp < 30; temp ++){
        printf("当前温度%d\n", temp);
    }
    printf("停止加热，当前温度已到达 %d\n", temp);
    return 0;
}