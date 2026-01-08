#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <limits.h>
#include <time.h>
#define N 4
void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}
int graph[N][N] = {
    {0,10,15,20},
    {10,0,35,25},
    {15,35,0,30},
    {20,25,30,0}
};
int calcCost(int path[]){
    int cost = 0;
    for(int i = 0;i < N - 1;i++)
        cost += graph[path[i]][path[i + 1]];
    cost += graph[path[N - 1]][path[0]];
    return cost;
}
void permute(int *path,int l,int r,int *minCost){
    if(l == r){
        int c = calcCost(path);
        if(c < *minCost)
            *minCost = c;
        return;
    }
    for(int i = l;i <= r;i++){
        swap(&path[l],&path[i]);
        permute(path,l + 1,r,minCost);
        swap(&path[l],&path[i]);
    }
}
int main(){
    int shmid = shmget(IPC_PRIVATE,sizeof(int),IPC_CREAT | 0666);
    int *minCost = (int *)shmat(shmid,NULL,0);
    *minCost = 99999999;
    int basePath[N] = {0,1,2,3};
    time_t start = clock();
    for(int i = 1;i < N;i++){
        pid_t pid = fork();
        if(pid == 0){
            int path[N];
            for(int j = 0; j < N; j++) 
                path[j] = basePath[j];
            swap(&path[1], &path[i]);
            int localMin = 99999999;
            permute(path,2,N - 1,&localMin);
            if(localMin < *minCost)
                *minCost = localMin;
            shmdt(minCost);
            exit(0);
        }
    }
    for(int i = 1;i < N;i++)
        wait(NULL);
    time_t end = clock();
    printf("Minimum cost (process): %d\n",*minCost);
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("execution time: %.6f sec\n",time_taken);
    shmdt(minCost);
    shmctl(shmid,IPC_RMID,NULL);
    return 0;
}
