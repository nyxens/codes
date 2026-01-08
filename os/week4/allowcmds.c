#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main(){
    char input[50];
    pid_t pid;
    printf("Enter a command: ");
    fgets(input,sizeof(input),stdin);
    input[strcspn(input, "\n")] = '\0';
    if(strcmp(input,"wc")!=0 && strcmp(input,"mv")!=0 && strcmp(input,"cp")!=0 && strcmp(input,"pwd")!=0 && strcmp(input,"cat")!=0 && strcmp(input,"ls")!=0){
    printf("Command not supported yet. Please try implementing it yourself!\n");
    return 0;
    }
    pid = fork();
    if (pid < 0) {
    perror("fork failed");
    return 1;
    }
    else if (pid == 0) {
    printf("Child Process: PID = %d, Parent PID = %d\n", getpid(), getppid());
    char *args[3] = {NULL, NULL, NULL};
    args[0] = input;
    execvp(args[0], args);
    perror("exec failed");
    exit(1);
    }
    else{
        printf("Parent Process: PID = %d, Child PID = %d\n", getpid(), pid);
        wait(NULL);
        printf("Parent: Child process finished execution\n");
    }
    return 0;
}
