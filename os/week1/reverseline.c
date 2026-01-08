#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100
#define MAX1 256
int main(){
    FILE *fp;
    char filename[] = "input.txt";
    char lines[MAX][MAX1];
    int count = 0;
    fp = fopen(filename,"w");
    if(fp == NULL){
        printf("cannot open file.\n");
        return 1;
    }
    printf("Enter text(type END to stop):\n");
    while(count < MAX && fgets(lines[count],MAX1,stdin)){
        if(strncmp(lines[count],"END",3) == 0)
            break;
        fputs(lines[count],fp);
        count++;
    }
    fclose(fp);
    fp = fopen(filename,"r");
    if(fp == NULL){
        printf("Error: cannot open file for reading.\n");
        return 1;
    }
    count = 0;
    while(count < MAX && fgets(lines[count],MAX1,fp)){
        count++;
    }
    fclose(fp);
    printf("\nFile contents in reverse order:\n");
    for(int i = count - 1; i >= 0; i--){
        printf("%s",lines[i]);
    }
    return 0;
}
