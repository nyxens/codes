#include <stdio.h>
#include <pthread.h>
#include <time.h>
#define N 3
int A[N][N] = {{1,2,3},{4,5,6},{7,8,9}};
int B[N][N] = {{9,8,7},{6,5,4},{3,2,1}};
int C[N][N];
void* multiply_element(void* arg){
    int *indices = (int*)arg;
    int row = indices[0];
    int col = indices[1];
    int sum = 0;
    printf("Thread %lu computing C[%d][%d]\n",pthread_self(),row,col);
    for(int k=0;k<N;k++){
        sum += A[row][k] * B[k][col];
    }   
    C[row][col] = sum;
    pthread_exit(0);
}
int main(){
    clock_t start = clock();
    pthread_t threads[N*N];
    int indices[N*N][2];
    int t = 0;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            indices[t][0] = i;
            indices[t][1] = j;
            pthread_create(&threads[t],NULL,multiply_element,(void*)indices[t]);
            t++;
        }
    }
    for(int i=0;i<N*N;i++){
        pthread_join(threads[i], NULL);
    }
    clock_t end = clock();
    printf("Resultant Matrix(Threads):\n");
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++)
            printf("%d ",C[i][j]);
        printf("\n");
    }
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("Sequential execution time: %.6f sec\n",time_taken);
    return 0;
}