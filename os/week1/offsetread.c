#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
int main(){
    int fd,n;
    char filename[100],buffer[31];
    long offset;
    printf("Enter filename: ");
    scanf("%s",filename);
    printf("Enter byte offset: ");
    scanf("%ld",&offset);
    fd = open(filename,O_RDONLY);
    if(fd < 0){ 
        printf("Cannot open file\n"); 
        return 1; 
    }
    if(lseek(fd,offset,SEEK_SET) < 0){ 
        printf("Invalid offset\n"); 
        close(fd); 
        return 1; 
    }
    n = read(fd,buffer,30);
    buffer[n] = '\0';
    printf("Data: %s\n",buffer);
    close(fd);
    return 0;
}
