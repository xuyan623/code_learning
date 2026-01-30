#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int ture_data;

int random_range(int min, int max)
{
    return min + rand() % (max - min + 1);
}

int for_loop (void)
{
    int min = 0, max = 50;
    int i = random_range(min, max);
    for(size_t times = 5;times > 0; times--)
    {
        if(i > ture_data)
        {
            max = i;
            i = random_range(min, max);
        }
        else if(i < ture_data)
        {
            min = i;
            i = random_range(min, max);
        }
        else
        {
            break;
        }
        printf("for_loop guess ture_data = %d\n", i);
    }
    return i;
} 

int goto_loop (void)
{
    goto Loop_initialize_position;
    Loop_initialize_position:
        ;
        size_t times = 5;
        int min = 0, max = 50;
        int i;
    Loop_start_position:
        i = random_range(min, max);
        printf("goto_loop guess ture_data = %d\n", i);
        goto Loop_check_position;

    Loop_check_position:
        if(i > ture_data)
        {
            max = i;
        }
        else if(i < ture_data)
        {
            min = i;
        }
        else
        {
            goto Loop_end_position;
        }
        times--;
        if(times > 0)
        {
            goto Loop_start_position;
        }

    Loop_end_position:
        return i;
}

int main (void)
{
    srand((unsigned int)time(NULL));

    ture_data =  random_range(0, 50);
    printf("ture_data = %d\n", ture_data);

    int data_for = for_loop();
    if(data_for == ture_data)
    {
        printf("for_loop is right\n");
    }
    int data_goto = goto_loop();
    if(data_goto == ture_data)
    {
        printf("goto_loop is right\n");
    }
    return 0;
}