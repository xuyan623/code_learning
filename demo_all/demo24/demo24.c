#include <stdio.h>
#define MESSAGE "You wish!"
#define MAX_ARRAY_LENGTH 20
#define SQUARE(x) (x)*(x)

int main(void)
{
   printf("Here is the message: %s\n", MESSAGE); 
   printf("max array length : %d\n", MAX_ARRAY_LENGTH );   
   printf("10 * 10 =  %d\n", SQUARE(10));   
   return 0;
}