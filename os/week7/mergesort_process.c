#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <time.h>
void merge(int *arr,int l,int m,int r){
    int n1 = m-l+1;
    int n2 = r-m;
    int L[n1],R[n2];
    for(int i = 0; i < n1; i++)
        L[i] = arr[l+i];
    for(int j = 0; j < n2; j++)
        R[j] = arr[m+1+j];
    int i = 0,j = 0,k = l;
    while(i < n1 && j < n2){
        if(L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) 
        arr[k++] = L[i++];
    while (j < n2) 
        arr[k++] = R[j++];
}
void mergeSort(int *arr,int l,int r){
    if (l >= r)
        return;
    int m = (l+r)/2;
    pid_t left_pid = fork();
    if(left_pid == 0){
        mergeSort(arr,l,m);
        exit(0);
    } 
    else{
        pid_t right_pid = fork();
        if(right_pid == 0){
            mergeSort(arr,m+1,r);
            exit(0);
        }else{
            waitpid(left_pid,NULL,0);
            waitpid(right_pid,NULL,0);
            merge(arr,l,m,r);
        }
    }
}
int main() {
    int A[] = {12,43,22,55,34,65,87,66,4,77,86,76,99,46};
    int n = sizeof(A) / sizeof(A[0]);
    time_t start = clock();
    mergeSort(A,0,n - 1);
    time_t end = clock();

    printf("Sorted array (process): ");
    for (int i = 0; i < n; i++)
        printf("%d ",A[i]);
    printf("\n");
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution time: %.6f sec\n",time_taken);
    return 0;
}
