#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5
sem_t computer[N];

void *Student(void *num) {
    int id = *(int *)num;

    printf("Student %d is waiting...\n", id);
    sleep(1);

    sem_wait(&computer[id]);
    sem_wait(&computer[(id + 1) % N]);

    printf("Student %d is computing...\n", id);
    sleep(2);


    sem_post(&computer[id]);
    sem_post(&computer[(id + 1) % N]);

    printf("Student %d finished computing and left.\n", id);

    return NULL;
}

int main() {
    pthread_t tid[N];
    int ids[N];

    for (int i = 0; i < N; i++)
        sem_init(&computer[i], 0, 1);

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&tid[i], NULL, Student, &ids[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(tid[i], NULL);

    for (int i = 0; i < N; i++)
        sem_destroy(&computer[i]);

    return 0;
}
