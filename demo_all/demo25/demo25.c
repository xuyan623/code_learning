#include <stdio.h>

typedef unsigned int uint;

typedef struct{
   char title[50];
   char author[50];
   int id;
}定义书籍;

int main(void)
{
   定义书籍 book1 = {"a语言", "xiaozhi", 2054361215};
   printf("%s\n", book1.title);
   printf("%s\n", book1.author);
   printf("%d\n", book1.id);
   unsigned int a = 10;
   uint b = 20;
   return 0;
}