#include <stdio.h>

struct student_file
{
    char name[10];
    int num;
    float score;
};

int main()
{
    void Print1(struct student_file *student1);
    struct student_file student1 = {"xiaoming", 20256546, 80.00};
    Print1(&student1);
}

void Print1(struct student_file *student1)
{
    printf("%s %d %f", student1->name, student1->num, student1->score);
}