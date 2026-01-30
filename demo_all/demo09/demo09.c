#include <stdio.h>

int main() {
    int a = 21, b = 10, c = 0;
    c = a + b;
    c = a - b;
    c = a * b;
    c = a / b;
    printf("c = a / b = %d\n", c);
    c = a % b;
    printf("c = a %% b = %d\n", c);
    c = ++a;
    printf("c = a++ = %d\n", c);
    c = --a;
    printf("c = a-- = %d\n", c);

    return 0;
}