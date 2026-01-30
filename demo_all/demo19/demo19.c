#include <stdio.h>
//比较两个数值的大小，打印最大的一个
void max(int a, int b){
    if(a > b){
        printf("max = %d\n",a);
    }else{
        printf("max = %d\n",b);
    }
}

int main() {
    int a = 10, b = 11;
    max(a, b);
    a = 20;
    b = 25;
    max(a, b);
    return 0;
}