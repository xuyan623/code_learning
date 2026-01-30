#include <stdio.h>

int main()
{
    int times = 0;
    scanf("%d", &times);
    for(int i = 1; i <= times; i++){
        char PAT[101];
        scanf("%s", PAT);
        int requirement1 = PAT_ensure(PAT, strlen(PAT));
        int requirement2 = xPATx_ensure(PAT, strlen(PAT));
        int requirement3 = mult_formula(PAT, strlen(PAT));
        if((requirement1 == 1) && ((requirement2 == 1) || (requirement3 == 1))){
            printf("YES\n");
        }else{
            printf("NO\n");
        }
    }

}

int PAT_ensure(char *PAT, int len)
{
    int Pn = 0;
    int Tn = 0;
    int An = 0;
    for(int i = 0; i < len; i++){
        if(PAT[i] == 'P'){
            Pn++;
        }else if(PAT[i] == 'T'){
            if(Pn == 0){
                return -1;
            }else{
                Tn++;
            }
        }else if(PAT[i] == 'A'){
            An++;
        }else{
            return -1;
        }
    }
    if((Pn == 1) && (Tn == 1) && (An != 0)){
        return 1;
    }else{
        return -1;
    }
}

int xPATx_ensure(char *PAT, int len)
{
    int n = 0;
    int storage = 0;
    for(int i = 0; i < len; i++){
        if(PAT[i] == 'A'){
            n++;
        }else if((PAT[i] == 'P') && (PAT[i + 1] == 'A') && (PAT[i + 2] == 'T')){
            i = i + 2;
            storage = n;
            n = 0;
        }else{
            return -1;
        }
    }
    if(storage == n){
        return 1;
    }else{
        return -1;
    }
}

int mult_formula(char *PAT, int len)
{
    int pre_n = 0;
    int mid_n = 0;
    int suf_n = 0;
    int P = 0;
    int T = 0;
    for(int i = 0; i < len; i++){
        if(PAT[i] == 'P'){
            P = 1;
        }else if(PAT[i] == 'T'){
            T = 1;
        }else if((PAT[i] == 'A') && (P == 0)){
            pre_n++;
        }else if((PAT[i] == 'A') && (P == 1) && (T == 0)){
            mid_n++;
        }else if((PAT[i] == 'A') && (P == 1) && (T == 1)){
            suf_n++;
        }else{
            return -1;
        }
    }
    if((mid_n >= 1) && (pre_n * mid_n == suf_n)){
        return 1;
    }else{
        return -1;
    }
}