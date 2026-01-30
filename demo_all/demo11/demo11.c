#include <stdio.h>

int main() {
    int a = 2, b = 0;
    if(a && b){
        printf("a && b 条件为真\n");
    }else{
        printf("a && b 条件为假\n");
    }

    if(a || b){
        printf("a || b 条件为真\n");
    }else{
        printf("a || b 条件为假\n");
    }
    if(!a){
        printf("!a 为真\n");
    }else{
        printf("!a 为假\n");

    }
    return 0;
}