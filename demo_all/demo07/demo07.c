#include <stdio.h>

int main() {
    //1~200kg
    unsigned char wight1, wight2;
    wight1 = 60;
    wight2 = 70;
    //id
    unsigned long id = 202502301;

    float height = 1.9f;

    printf("wight1 = %d kg, wight2 = %d kg\n", wight1, wight2);

    printf("id = %ld \n", id);
    printf("height = %0.1f \n", height);

    return 0;
}