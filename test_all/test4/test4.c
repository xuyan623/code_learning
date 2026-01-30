#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 10
#define MAX_ID_LENGTH 10

typedef struct
{
    char *name;
    char *id;
    int score;
}studentInformation;



int main()
{
    int student_num = 0;
    scanf("%d", &student_num);
    studentInformation *students = (studentInformation *)malloc(student_num * sizeof(studentInformation));
    for(int i = 0; i < student_num; i++){
        students[i].name = (char *)malloc(MAX_NAME_LENGTH * sizeof(char));
        students[i].id = (char *)malloc(MAX_ID_LENGTH * sizeof(char));
    }
    for(int i = 0; i < student_num; i++){
        scanf("%s %s %d", students[i].name, students[i].id, &students[i].score);
    }
    for(int i = 0; i < student_num - 1; i++){
        for(int j = 0; j < student_num - 1 - i; j++){
            if(students[j].score > students[j + 1].score){
                studentInformation temp1 = students[j + 1];
                students[j + 1] = students[j];
                students[j] = temp1;
            }
        }
    }
    printf("%s %s\n", students[student_num - 1].name, students[student_num - 1].id);
    printf("%s %s", students[0].name, students[0].id);
}