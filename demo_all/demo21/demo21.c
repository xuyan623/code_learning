#include <stdio.h>
#include <string.h>


int main() {
    //char name[8] = {'x', 'i', 'a', 'o', 'z', 'h', 'i', '\0'};
    char name[] = "xiaozhi";
    printf("%s\n", name);
    char name2[20];
    strcpy(name2, name);
    printf("%s\n", name2);
    char name3[30];
    strcpy(name3, name);
    strcat(name3, name2);
    printf("%s\n", name3);
    printf("%d\n", (int)strlen(name3));
    scanf("%s", name3);
    if(strcmp(name, name3)){
        printf("输入错误\n");
    }else{
        printf("输入正确\n");
    }

    return 0;
}