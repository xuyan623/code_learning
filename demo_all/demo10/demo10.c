#include <stdio.h>

int main() {
    int a = 10, b = 20;
    if(a == b){
        printf("a = b\n");
    }else{
        printf("a != b\n");
    }

    if(a + b > a){
        printf("a + b > a\n");
    }else{
        printf("a + b <= a\n");
    }
    return 0;
}