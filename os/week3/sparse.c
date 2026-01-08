#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) != 0) {
        perror("stat failed");
        return 1;
    }

    printf("File: %s\n", argv[1]);
    printf("Logical size (bytes): %lld\n", (long long)st.st_size);
    printf("Disk blocks used: %lld (block size = 512 bytes)\n", (long long)st.st_blocks);

    if ((long long)st.st_blocks * 512 < (long long)st.st_size) {
        printf("Result: File is sparse \n");
    } else {
        printf("Result: File is NOT sparse \n");
    }

    return 0;
}
