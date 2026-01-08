#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
int main(){
    FILE *fp;
    char filename[100];
    char ch;
    int vowels = 0,digits = 0;
    printf("Enter filename: ");
    scanf("%s",filename);
    fp = fopen(filename,"r");
    if(fp == NULL){
        printf("Error: Cannot open file %s\n",filename);
        return 1;
    }
    while((ch = fgetc(fp)) != EOF){
        ch = tolower(ch);
        if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u'){
            vowels++;
        }
        if(isdigit(ch)){
            digits++;
        }
    }
    fclose(fp);
    printf("Total vowels: %d\n",vowels);
    printf("Total digits: %d\n",digits);
    return 0;
}
