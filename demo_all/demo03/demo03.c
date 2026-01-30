#include <stdio.h>
#include <stdlib.h>

#define FILENAME_FORMAT "./file%d.txt"
#define WRITEWORDS "These words are written in file.\n这是新加入的文件内容\n"

int main(){
    FILE *fd = NULL;
    size_t Nmemb = 1;

    for (int i = 1; i <= 100; i++) {
        char filename[50];
        sprintf(filename, FILENAME_FORMAT, i);
        
        fd = fopen(filename, "a");
        if (NULL == fd){
            perror("open");
            return -1;
        }
        
        fwrite(WRITEWORDS, sizeof(char), sizeof(WRITEWORDS) - 1, fd); 
        fclose(fd);
        fd = NULL;
    }

    return 0;
}