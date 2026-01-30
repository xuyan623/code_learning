#include <stdio.h>
#include "test212.h"

int main(void)
{
    int *data1 = init_data();
    //int *data1 = get_data();  // 获取data2的地址
    
    // 使用指针访问数组元素
    printf("First element: %d\n", data1[0]);
    printf("Array size: %d\n", get_data_size());
    
    // 使用专门的函数访问
    printf("Element at index 2: %d\n", get_data_element(2));
    
    // 修改元素
    set_data_element(1, 100);
    printf("Modified element at index 1: %d\n", get_data_element(1));
    
    return 0;
}