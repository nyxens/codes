#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
struct arg{
    int* arr;
    int l;
    int r;
};
void merge(int* arr,int l,int m,int r){
    int n1 = m-l+1;
    int n2 = r-m;
    int L[n1],R[n2];
    for(int i = 0;i < n1;i++) 
        L[i] = arr[l+i];
    for(int j = 0;j < n2;j++)
        R[j] = arr[m+1+j];
    int i = 0,j = 0,k = l;
    while (i < n1 && j < n2){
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
void *mergeSort(void *arg){
    struct arg *x = (struct arg *)arg;
    int l = x->l;
    int r = x->r;
    int *arr = x->arr;
    if(l < r){
        int m = (l + r)/2;
        struct arg left = {arr,l,m};
        struct arg right = {arr,m+1,r};
        pthread_t t1,t2;
        pthread_create(&t1,NULL,mergeSort,&left);
        pthread_create(&t2,NULL,mergeSort,&right);
        pthread_join(t1,NULL);
        pthread_join(t2,NULL);
        merge(arr,l,m,r);
    }
    return NULL;
}
int main(){
    int A[] = {12,43,22,55,34,65,87,66,4,77,86,76,99,46};
    int n = sizeof(A)/sizeof(A[0]);
    struct arg data = {A,0,n-1};
    time_t start = clock();
    pthread_t central;
    pthread_create(&central,NULL,mergeSort,&data);
    pthread_join(central,NULL);
    time_t end = clock();
    printf("Sorted array (Threads): ");
    for(int i = 0; i < n; i++) 
        printf("%d ",A[i]);
    printf("\n");
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("execution time: %.6f sec\n",time_taken);
    return 0;
}