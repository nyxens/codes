#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
struct arg{
    int* arr;
    int l;
    int r;
};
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
void *quickSort(void *arg){
    struct arg *x = (struct arg *)arg;
    int l = x->l;
    int r = x->r;
    int *arr = x->arr;
    if(l < r){
        int pvt = part(arr,l,r);
        struct arg left = {arr,l,pvt-1};
        struct arg right = {arr,pvt+1,r};
        pthread_t t1,t2;
        pthread_create(&t1,NULL,quickSort,&left);
        pthread_create(&t2,NULL,quickSort,&right);
        pthread_join(t1,NULL);
        pthread_join(t2,NULL);
    }
    return NULL;
}
int main(){
    int A[] = {12,43,22,55,34,65,87,66,4,77,86,76,99,46};
    int n = sizeof(A)/sizeof(A[0]);
    struct arg data = {A,0,n-1};
    time_t start = clock();
    pthread_t central;
    pthread_create(&central,NULL,quickSort,&data);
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