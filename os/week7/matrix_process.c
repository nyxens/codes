#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>
#define N 3
int A[N][N] = {{1,2,3},{4,5,6},{7,8,9}};
int B[N][N] = {{9,8,7},{6,5,4},{3,2,1}};
int C[N][N];
int main(){
    clock_t start = clock();
    pid_t pid;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            pid = fork();
            if(pid < 0){
                printf("Fork failed\n");
                exit(1);
            }
            else if(pid == 0){
                int sum = 0;
                for(int k=0;k<N;k++)
                sum += A[i][k] * B[k][j];
                printf("C[%d][%d] = %d (computed by child PID %d)\n",i,j,sum,getpid());
                exit(0);
            }
        }
    }
    while(wait(NULL)> 0);
    clock_t end = clock();
    printf("Matrix multiplication with processes completed.\n");
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("Sequential execution time: %.6f sec\n",time_taken);
    return 0;
}