#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
int main(){
    int fd;
    char str1[100], buffer[200];
    off_t mid;
    ssize_t n;
    printf("Enter a string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';
    fd = open("sample.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if(fd < 0){
        printf("Error opening file\n");
        return 1;
    }
    write(fd, str1, strlen(str1)); 
    mid = strlen(str1) / 2;
    lseek(fd, mid, SEEK_SET);  
    write(fd, "XYZ", 3);      
    lseek(fd, 0, SEEK_SET);  
    n = read(fd, buffer, sizeof(buffer) - 1);
    buffer[n] = '\0';
    printf("Final file content: %s\n", buffer);
    close(fd);
    return 0;
}
