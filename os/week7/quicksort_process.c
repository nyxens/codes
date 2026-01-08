#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <time.h>
void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}
int part(int* arr,int s,int e){
    int pvt=arr[e];
    int i=s-1;
    for(int j=s;j<e;j++){
        if(arr[j]<=pvt){
            i++;
            swap(&arr[i],&arr[j]);
        }
    }
    i++;
    swap(&arr[i],&arr[e]);
    return i;
}
void quickSort(int *arr,int l,int r){
    if (l >= r)
        return;
    int pvt = part(arr,l,r);
    pid_t left_pid = fork();
    if(left_pid == 0){
        quickSort(arr,l,pvt-1);
        exit(0);
    } 
    else{
        pid_t right_pid = fork();
        if(right_pid == 0){
            quickSort(arr,pvt+1,r);
            exit(0);
        }else{
            waitpid(left_pid,NULL,0);
            waitpid(right_pid,NULL,0);
        }
    }
}
int main() {
    int A[] = {12,43,22,55,34,65,87,66,4,77,86,76,99,46};
    int n = sizeof(A) / sizeof(A[0]);
    int shmid = shmget(IPC_PRIVATE, n * sizeof(int), IPC_CREAT | 0666);
    if(shmid < 0){
        perror("shmget");
        exit(1);
    }
    int *shared_array = (int *)shmat(shmid, NULL, 0);
    if(shared_array == (void *)-1){
        perror("shmat");
        exit(1);
    }
    for(int i = 0; i < n; i++)
        shared_array[i] = A[i];
    time_t start = clock();
    quickSort(shared_array,0,n - 1);
    time_t end = clock();
    printf("Sorted array (process): ");
    for(int i = 0; i < n; i++)
        printf("%d ",shared_array[i]);
    printf("\n");
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution time: %.6f sec\n",time_taken);
    shmdt(shared_array);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
