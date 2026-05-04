#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(){
    char a[] = "0123456";
    printf("%s\n",a);
    char* b = (char*)malloc(sizeof(char)*7);
    strcpy(b,&a[2]);
    printf("%s\n",b);

    char **c = (char**)malloc(sizeof(char*)*100);
    for(int i = 0; i < 100;i++){
        c[i] = (char*)malloc(sizeof(char)* 4);
        memset(c[i], 'A', sizeof(char)*3);
        c[i][3] = '\0';
        // c[i][1] = 'B';
        // c[i][2] = 'C';
        // c[i][3] = '\0';
    }
    for(int i = 0; i < 100; i++){
        printf("%s\n",c[i]);
    }
    char asb = 'A';
    if(asb >= 'A' && asb <= 'Z' || asb >= 'a' && asb <= 'z'){

    }
    if(asb >= '0' && asb <= '9')
    if(asb == ' ' || asb == '\n'){}

    return 0;
}