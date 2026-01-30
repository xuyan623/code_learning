#include <stdio.h>
#include <stdlib.h>

//数组查找
int arrSearech(int *arr, int arrSize, int target)
{
    for(int i = 0; i < arrSize; i++){
        if(arr[i] == target){
            return 1;
        }
    }
    return -1;
}


int main()
{
    int num = 0;//任务数
    scanf("%d", &num);
    int *figure;//待检数数组
    figure = (int *)malloc(num * sizeof(int));
    int *store;//覆盖数数组
    int store_capacity = 50;
    store = (int *)malloc(store_capacity * sizeof(int));
    int store_size = 0;
    int *key_figure;//关键数数组
    key_figure = (int *)malloc(num * sizeof(int));
    int key_figure_size = 0;
    //填待检数
    for(int i = 0; i < num; i++){
        scanf("%d", &figure[i]);
    }
    //猜想推演并储存覆盖数
    for(int i = 0; i < num; i++){
        int n = figure[i];
        while(n != 1){
            if(n % 2 == 0){
                n = n / 2;
            }else{
                n = (3 * n + 1) / 2;
            }
            int index = arrSearech(store, store_size, n);
            if(index == -1){
                store[store_size] = n;
                store_size++;
                if(store_size >= store_capacity){
                    store_capacity *= 2;
                    store = (int *)realloc(store, store_capacity * sizeof(int));
                }
            }
        }
    }
    //筛选关键数
    for(int i = 0; i < num; i++){
        int index = arrSearech(store, store_size, figure[i]);
        if(index == -1){
            key_figure[key_figure_size] = figure[i];
            key_figure_size++;
        }
    }
    //关键数数组排序
    for(int i = 0; i < key_figure_size - 1; i++){
        for(int j = 0; j < key_figure_size - i - 1; j++){
            int k = 0;
            if(key_figure[j] < key_figure[j + 1]){
                k = key_figure[j];
                key_figure[j] = key_figure[j + 1];
                key_figure[j + 1] = k;
            }
        }
    }
    //输出关键数
    if(key_figure_size > 0){
        printf("%d", key_figure[0]);
        for (int i = 1; i < key_figure_size; i++){
            printf(" %d", key_figure[i]);
        }
    }
    free(figure);
    free(store);    
    free(key_figure);
    return 0;
}


