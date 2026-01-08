#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 1024

int main() {
    char filename[256] = "input.txt"; // fixed filename, or you can ask user
    FILE *fp;
    char buffer[MAX_LENGTH];
    char *lines[MAX_LINES];
    int count = 0;

    // Step 1: Take input and store in file
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error creating file");
        return 1;
    }

    printf("Enter text (crt + D to end ):\n");

    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        if (strcmp(buffer, "END\n") == 0 || strcmp(buffer, "END\r\n") == 0) break;
        fputs(buffer, fp);
    }

    fclose(fp);

    // Step 2: Reopen file for reading
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Step 3: Read file into memory
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        lines[count] = malloc(strlen(buffer) + 1);
        if (lines[count] == NULL) {
            perror("Memory allocation failed");
            return 1;
        }
        strcpy(lines[count], buffer);
        count++;
        if (count >= MAX_LINES) break;
    }
    fclose(fp);

    // Step 4: Print in reverse order
    printf("\n--- File in Reverse Order ---\n");
    for (int i = count - 1; i >= 0; i--) {
        printf("%s", lines[i]);
        free(lines[i]); // free memory
    }

    return 0;
}
