#include <stdio.h>

int main() {
    int a[6] = {10, 11, 12, 13, 14,15};
    printf("a0 = %d\n",a[0]);
    int b[100];
    printf("b100 = %d\n",b[100]);
    for(int index = 0; index <= 100; index ++){
        b[index] = index;
    }
    printf("b100 = %d\n",b[100]);
    int size = sizeof(b)/sizeof(int);
    printf("size = %d\n", size);
    return 0;
}