// test212.c
#include <stdio.h>

int data2[5] = {1, 2, 3, 4};

int* init_data(void)
{
    return data2;
}

int* get_data(void)
{
    return data2;
}

// 提供获取特定元素的函数
int get_data_element(int index)
{
    if(index >= 0 && index < 5)
        return data2[index];
    else
        return -1;  // 错误值
}

// 提供设置特定元素的函数
void set_data_element(int index, int value)
{
    if(index >= 0 && index < 5)
        data2[index] = value;
}

// 获取数组大小的函数
int get_data_size(void)
{
    return sizeof(data2)/sizeof(data2[0]);
}