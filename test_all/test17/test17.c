#include <stdio.h>
#include "test172.h"

int main (void)
{
    rect_t rect = funcInit();

    rect.shapTrait.setHeight(&rect.shapTrait, 8);
    rect.shapTrait.setWidth(&rect.shapTrait, 16);

    printf("%d\n", rect.getArea(&rect));

    return 0;
}