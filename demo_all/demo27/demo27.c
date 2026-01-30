#include <stdio.h>

int main(){
   int a = -100;
   unsigned int d = 100;
   double b = 10.01f;
   char s[] = "dasfas";
   printf("a =  %d\n", a);
   printf("a =  %u\n", d);
   printf("a =  %0.2f\n", b);
   printf("a =  %s\n", s);

   scanf("%d", &a);
   printf("a =  %d\n", a);
   scanf("%s", s);
   printf("s =  %s\n", s);

   return 0;
}