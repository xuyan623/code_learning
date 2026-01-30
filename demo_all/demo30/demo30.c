#include <stdio.h>
#include <stdlib.h>

// 动态数组结构
typedef struct {
    int *data;      // 指向数组数据的指针
    size_t size;    // 当前元素数量
    size_t capacity; // 当前分配的内存容量
} DynamicArray;

// 初始化动态数组
void init_array(DynamicArray *arr, size_t initial_capacity) {
    arr->data = (int *)malloc(initial_capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initial_capacity;
}

// 向动态数组添加元素
void add_element(DynamicArray *arr, int value) {
    // 检查是否需要扩容
    if (arr->size >= arr->capacity) {
        // 通常将容量加倍以减少频繁的重新分配
        arr->capacity *= 2;
        arr->data = (int *)realloc(arr->data, arr->capacity * sizeof(int));
        printf("扩容至 %zu 元素\n", arr->capacity);
    }
    
    // 添加新元素
    arr->data[arr->size] = value;
    arr->size++;
}

// 打印数组内容
void print_array(const DynamicArray *arr) {
    printf("数组内容: [");
    for (size_t i = 0; i < arr->size; i++) {
        printf("%d", arr->data[i]);
        if (i < arr->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    printf("当前大小: %zu, 容量: %zu\n", arr->size, arr->capacity);
}

// 释放动态数组内存
void free_array(DynamicArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

int main() {
    DynamicArray arr;
    
    // 初始化数组，初始容量为5
    init_array(&arr, 5);
    
    printf("动态数组演示\n");
    printf("============\n\n");
    
    // 添加元素
    for (int i = 0; i < 15; i++) {
        int value = i * 10;
        printf("添加元素: %d\n", value);
        add_element(&arr, value);
    }
    
    printf("\n");
    print_array(&arr);
    
    // 释放内存
    free_array(&arr);
    
    return 0;
}