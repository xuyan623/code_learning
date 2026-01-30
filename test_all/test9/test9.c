#include <stdio.h>
#include <string.h>

int main()
{

    char sentence[81];
    char word_arr[40][81];
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
    int letter_num = strlen(sentence);
    int word_site = 0;
    int word_letter_site = 0;
    for(size_t i = 0; i <= letter_num; i++){
        if(sentence[i] != '\0' && sentence[i] != ' '){
            word_arr[word_site][word_letter_site] = sentence[i];
            word_letter_site++;
        }else{
            word_arr[word_site][word_letter_site] = '\0';
            word_site++;
            word_letter_site = 0;
        }
    }

    for(int i = word_site - 1; i >= 0; i--){
        printf("%s", word_arr[i]);
        if(i > 0){
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}