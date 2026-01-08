#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
int main(){
    int fd,n;
    char filename[100],str[100],buffer[200];
    long offset;
    printf("Filename: ");
    scanf("%s",filename);
    fd = open(filename,O_RDWR | O_CREAT,0644);
    while (1){
        printf("Offset (-1 to exit): ");
        scanf("%ld",&offset);
        if (offset < 0) 
            break;
        printf("String: ");
        scanf("%s",str);
        lseek(fd,offset,SEEK_SET);
        write(fd,str,strlen(str));
        lseek(fd,0,SEEK_SET);
        n = read(fd,buffer,sizeof(buffer)-1);
        buffer[n] = '\0';
        printf("File: %s\n",buffer);
    }
    close(fd);
    return 0;
}
