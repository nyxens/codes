#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main() {
char input[50];
pid_t pid;

printf("Enter a command: ");
fgets(input, sizeof(input), stdin);

input[strcspn(input, "\n")] = '\0';
 
if ( exists_in_array(input) != 1) {
printf("Command not supported yet. Please try implementing it yourself!\n");
return 0;
}

pid = fork();
if (pid < 0) {
perror("fork failed");
return 1;
}
else if (pid == 0) {

printf("1 Child Process: PID = %d, Parent PID = %d\n", getpid(), getppid());
char *args[] = {input, NULL};
execvp(args[0], args);

perror("exec failed");
exit(1);
}
else {
printf("Parent Process: PID = %d, Child PID = %d\n", getpid(), pid);
wait(NULL);
printf("Parent: Child process finished execution\n");
}
return 0;

}


int exists_in_array(const char *str) {
    const char *arr[] = {
        "ls", "pwd", "mkdir", "rmdir", "rm", "cp", "mv", "cat", "head", "tail", "date"
    };
    int size = 11;
    for (int i = 0; i < size; ++i) {
        if (strcmp(str, arr[i]) == 0) {
            return 1;
        }
    }
    return 0; 
}

