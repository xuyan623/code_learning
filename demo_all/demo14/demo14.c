#include <stdio.h>

int main() {
    char grade = 'E';
    switch(grade){
        case 'A':
        printf("你真棒！\n");
        break;
        case 'B':
        printf("不错\n");
        break;
        case 'C':
        printf("继续努力\n");
        break;
        default:
        printf("最好再努力一下\n");
        break;
    }
    return 0;
}