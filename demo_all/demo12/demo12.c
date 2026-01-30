#include <stdio.h>

int main() {
    int a = 60, b = 13, c = 0;
    
    c = a & b;
    printf("c = %d\n", c);

    c = a | b;
    printf("c = %d\n", c);

    c = a ^ b;
    printf("c = %d\n", c);

    c = ~a;
    printf("c = %d\n", c);

    c = a << 2;
    printf("c = %d\n", c);

    c = a >> 2;
    printf("c = %d\n", c);

    return 0;
}