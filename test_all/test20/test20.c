#include <stdio.h>

typedef struct
{
    int a;
    int b;
    char c;
}abc_t;

abc_t* find_struct_from_b (int *member)
{
    uintptr_t offset = 0;
    abc_t *p;

    offset = (uintptr_t)&(((abc_t *)0)->b);
    p = (abc_t *)((char*)member - offset);

    return p;
}

int main (void)
{
    abc_t data = {
        .a = 1,
        .b = 2,
        .c = 3
    };
    abc_t *p = &data;
    abc_t *pt = find_struct_from_b(&(p->b));

    printf("a = %d, b = %d, c = %d\n", pt->a, pt->b, pt->c);
}