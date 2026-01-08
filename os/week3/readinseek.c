#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *fp;
    char filename[100];
    char text[100];
    long offset;

    printf("Enter filename: ");
    scanf("%99s", filename);

    fp = fopen(filename, "r+");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (1) {
        printf("\nEnter offset (-1 to quit): ");
        scanf("%ld", &offset);

        if (offset < 0)
            break;

        printf("Enter text to overwrite: ");
        scanf(" %[^\n]", text);  

        if (fseek(fp, offset, SEEK_SET) != 0) {
            perror("Error seeking in file");
            break;
        }

        fwrite(text, 1, strlen(text), fp);
        fflush(fp);

        printf("Overwritten at offset %ld \n", offset);
    }

    fclose(fp);
    return 0;
}
