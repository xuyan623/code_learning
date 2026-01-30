#include <stdio.h>

struct Books{
    char title[50];
    char author[50];
    int id;
};

int main() {
    struct Books book1 = {"aÓïÑÔ", "xiaozhi", 2054361215};
    struct Books book2 = {"bÓïÑÔ", "xiaozhi", 2015465435};
    struct Books book3 = {"cÓïÑÔ", "xiaozhi", 2012551215};
    printf("%s\n", book1.title);
    printf("%s\n", book1.author);
    printf("%d\n", book1.id);
    printfbook(&book1);
    printf("%s\n", book1.title);
    printf("%s\n", book1.author);
    printf("%d\n", book1.id);
    return 0;
}

void printfbook(struct Books *book){
    strcpy(book->author, "dazhi");

}