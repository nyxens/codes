#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#define N 5
sem_t computers[N];
void *Student(void *num) {
    int id = *(int *)num;
    printf("student %d is waiting...\n", id);
    sleep(1);
    sem_wait(&computers[id]);
    sem_wait(&computers[(id + 1) % N]);
    printf("student %d is working...\n", id);
    sleep(2);
    sem_post(&computers[id]);
    sem_post(&computers[(id + 1) % N]);
    printf("student %d finished working and left.\n", id);
    return NULL;
}
int main() {
    pthread_t tid[N];
    int ids[N];
    for (int i = 0; i < N; i++) sem_init(&computers[i], 0, 1);
    for (int i = 0; i < N; i++) {
    ids[i] = i;
    pthread_create(&tid[i], NULL, Student, &ids[i]);
    }
    for (int i = 0; i < N; i++) pthread_join(tid[i], NULL);
    for (int i = 0; i < N; i++) sem_destroy(&computers[i]);
    return 0;
}