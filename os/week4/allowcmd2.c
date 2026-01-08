#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
int main(){
    char command[100];
    while (1) {
        printf("mysh> ");
        scanf("%s", command);
        if (strcmp(command, "exit") == 0) {
            break;  // exit shell
        }
        else if (strcmp(command, "pwd") == 0) {
            char cwd[1024];
            getcwd(cwd, sizeof(cwd));
            printf("%s\n", cwd);
        }
        else if (strcmp(command, "cd") == 0) {
            char path[100];
            scanf("%s", path);
            if (chdir(path) != 0) {
                perror("cd failed");
            }
        }
        else if (strcmp(command, "echo") == 0) {
            char text[100];
            scanf(" %[^\n]", text);
            printf("%s\n", text);
        }
        else {
            printf("Command not supported without execvp: %s\n", command);
        }
    }
    return 0;
}

