#include <stdio.h>

int main() {
    int error = 1;
    int temp = 20;
    // while(temp < 30){
    //     printf("当前温度%d\n", temp);
    //     temp ++;
    //     if(error == 1){
    //         printf("出现故障\n");
    //         break;
    //     }
    // }
    do{
        scanf("%d", &error);
        if(error == 1){
            printf("出现故障\n");
            continue;
        }
        printf("检查完毕，此轮未发现故障\n");
        temp ++;
        printf("当前温度%d\n", temp);
    }while(temp < 30);

    printf("停止加热，当前温度已到达 %d\n", temp);
    // int temp = 0;
    // for(temp = 20; temp < 30; temp ++){
    //     printf("当前温度%d\n", temp);
    // }
    // printf("停止加热，当前温度已到达 %d\n", temp);
    return 0;
}