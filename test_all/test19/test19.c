#include <stdio.h>
#include "task192.h"

void __attribute__((weak)) config(void)
{
    printf("ok\n");
}

int main(void)
{
    config();
    return 0;
}
