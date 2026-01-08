#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char filename[100];
    int offset;
    char buffer[31];  // 30 bytes + 1 for '\0'

    // Ask for filename
    printf("Enter filename: ");
    scanf("%99s", filename);

    // Open file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Ask for offset
    printf("Enter offset (in bytes): ");
    scanf("%d", &offset);

    // Move file pointer
    if (fseek(fp, offset, SEEK_SET) != 0) {
        perror("Error seeking in file");
        fclose(fp);
        return 1;
    }

    // Read exactly 30 bytes
    size_t bytesRead = fread(buffer, 1, 30, fp);
    buffer[bytesRead] = '\0';  // Null-terminate for safe printing

    printf("\nContents from offset %d (30 bytes max):\n", offset);
    printf("%s\n", buffer);

    fclose(fp);
    return 0;
}
