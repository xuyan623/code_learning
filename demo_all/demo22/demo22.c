#include <stdio.h>
#include <string.h>

void swap(int *a, int *b){
    printf("before swap a = %d, b = %d\n", *a, *b);
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("after swap a = %d, b = %d\n", *a, *b);
    printf("swap函数中 a的地址%p b的地址%p\n", a, b);

}

int main() {
    int a = 10;
    int b = 20;
    // printf("a的地址=%p\n", &a);
    // printf("b的地址=%p\n", &b);

    // int *p;
    // p = &a;
    // printf("p指向的地址 %p\n", p);
    // printf("p指向的地址的值 %d\n", *p);
    printf("main函数中 a的地址%p b的地址%p\n", &a, &b);
    swap(&a, &b);
    printf("main -> after swap a = %d, b = %d\n", a, b);

    return 0;
}