#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char str1[200], str2[100], result[300];
    FILE *fp;

    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0'; 
    fp = fopen("string.txt", "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 1;
    }
    fputs(str1, fp);
    fclose(fp);

    fp = fopen("string.txt", "r");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return 1;
    }
    fgets(str1, sizeof(str1), fp);
    fclose(fp);

    printf("Enter the string to insert: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    int len1 = strlen(str1);
    int mid = len1 / 2;

    strncpy(result, str1, mid);
    result[mid] = '\0';
    strcat(result, str2);
    strcat(result, str1 + mid);

    printf("Result: %s\n", result);

    return 0;
}
