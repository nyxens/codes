#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_SPOONS 5
#define NUM_DISHES_TO_PRODUCE 10
#define NUM_STUDENTS 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t empty_slots;
sem_t full_slots;
sem_t mutex_buffer;

pthread_mutex_t spoons[NUM_SPOONS];

void* chef(void* arg) {
    for (int i = 0; i < NUM_DISHES_TO_PRODUCE; i++) {
        int dish = rand() % 100 + 1;

        sem_wait(&empty_slots);
        sem_wait(&mutex_buffer);

        buffer[in] = dish;
        printf("Chef produced dish %d at buffer index %d\n", dish, in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex_buffer);
        sem_post(&full_slots);

        sleep(rand() % 2);
    }
    return NULL;
}

void* student(void* arg) {
    int id = (int)(long)arg;
    int left = id;
    int right = (id + 1) % NUM_SPOONS;

    while (1) {
        sem_wait(&full_slots);
        sem_wait(&mutex_buffer);

        int dish = buffer[out];
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex_buffer);
        sem_post(&empty_slots);

        if (left < right) {
            pthread_mutex_lock(&spoons[left]);
            pthread_mutex_lock(&spoons[right]);
        } else {
            pthread_mutex_lock(&spoons[right]);
            pthread_mutex_lock(&spoons[left]);
        }

        printf("Student %d is eating dish %d with spoons %d and %d\n", id, dish, left, right);
        sleep(1);

        pthread_mutex_unlock(&spoons[right]);
        pthread_mutex_unlock(&spoons[left]);

        printf("Student %d finished eating dish %d\n", id, dish);

        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    pthread_t chef_thread, students[NUM_STUDENTS];

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    sem_init(&mutex_buffer, 0, 1);

    for (int i = 0; i < NUM_SPOONS; i++) {
        pthread_mutex_init(&spoons[i], NULL);
    }

    pthread_create(&chef_thread, NULL, chef, NULL);
    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_create(&students[i], NULL, student, (void*)(long)i);
    }

    pthread_join(chef_thread, NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    sem_destroy(&mutex_buffer);

    for (int i = 0; i < NUM_SPOONS; i++) {
        pthread_mutex_destroy(&spoons[i]);
    }

    return 0;
}
