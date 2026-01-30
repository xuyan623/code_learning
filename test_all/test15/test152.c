#include <stdio.h>


static int data = 0;

void set_data(int vlue)
{
    data = vlue;
}

int read_data(void)
{
    return data;
}
