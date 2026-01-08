#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <limits.h>
#define N 4
void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}
int graph[N][N] ={
{0,10,15,20},
{10,0,35,25},
{15,35,0,30},
{20,25,30,0}
};
int globalMin = INT_MAX;
pthread_mutex_t lock;
int calcCost(int path[]){
    int cost = 0;
    for(int i = 0; i < N-1; i++)
        cost += graph[path[i]][path[i + 1]];
    cost += graph[path[N-1]][path[0]];
    return cost;
}
void permute(int *path,int l,int r,int *minCost){
    if(l == r){
        int c = calcCost(path);
        if(c < *minCost)
            *minCost = c;
        return;
    }
    for(int i = l; i <= r; i++){
        swap(&path[i],&path[l]);
        permute(path,l + 1,r,minCost);
        swap(&path[i],&path[l]);
    }
}
void *tspThread(void *arg){
    int idx = *(int *)arg;
    int path[N] ={0,1,2,3};
    swap(&path[idx],&path[1]);
    int localMin = INT_MAX;
    permute(path,2,N-1,&localMin);
    pthread_mutex_lock(&lock);
    if(localMin < globalMin)
        globalMin = localMin;
    pthread_mutex_unlock(&lock);
    pthread_exit(NULL);
}
int main(){
    pthread_t threads[N-1];
    int idx[N-1];
    pthread_mutex_init(&lock,NULL);
    time_t start = clock();
    for(int i = 1; i < N; i++){
        idx[i-1] = i;
        pthread_create(&threads[i-1],NULL,tspThread,&idx[i-1]);
    }
    for(int i = 0; i < N-1; i++)
        pthread_join(threads[i],NULL);
    time_t end = clock();
    printf("Minimum cost(thread): %d\n",globalMin);
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("execution time: %.6f sec\n",time_taken);
    pthread_mutex_destroy(&lock);
    return 0;
}
