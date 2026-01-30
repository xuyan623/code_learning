#include <stdio.h>
#include <string.h>

typedef struct person pers_t;

struct person
{
    char name[20];
    int age;
    char* (*get_name)(pers_t *person);
    int (*get_age)(pers_t *person);
};

char* get_usa_person_name(pers_t *person)
{
    return person->name;
}

pers_t createUsaPerson(char name[], int age)
{
    pers_t usa_person;
    strcpy(usa_person.name, name);
    usa_person.age = age;
    usa_person.get_name = get_usa_person_name;
    return usa_person;
}

int main(void)
{
    pers_t person = createUsaPerson("xiaoming", 18);
    

    printf("%s\n", person.get_name(&person));
    return 0;
}