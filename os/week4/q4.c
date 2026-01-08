#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#define BUFFER_SIZE 5
#define NUM_STUDENTS 5   
#define NUM_DISHES_TO_PRODUCE 20
int buffer[BUFFER_SIZE];
int in = 0, out = 0;
int dishes_produced = 0;
int dishes_consumed = 0;
sem_t empty_slots;  
sem_t full_slots;   
pthread_mutex_t buffer_mutex = PTHREAD_MUTEX_INITIALIZER; 
pthread_mutex_t spoons[NUM_STUDENTS];
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;
void* chef(void* arg) {
    for (int i = 0; i < NUM_DISHES_TO_PRODUCE; i++) {
        int dish = rand() % 100 + 1;

        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        buffer[in] = dish;
        printf("Chef produced dish %d at buffer index %d\n", dish, in);
        in = (in + 1) % BUFFER_SIZE;
        dishes_produced++;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);

        sleep(rand() % 2); 
    }
    return NULL;
}

void* student(void* arg) {
    int id = (int)(long)arg;
    int left = id;
    int right = (id + 1) % NUM_STUDENTS;

    while (1) {
        pthread_mutex_lock(&count_mutex);
        if (dishes_consumed >= NUM_DISHES_TO_PRODUCE) {
            pthread_mutex_unlock(&count_mutex);
            break;
        }
        pthread_mutex_unlock(&count_mutex);

        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int dish = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        dishes_consumed++;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);

        int first = (left < right) ? left : right;
        int second = (left < right) ? right : left;

        pthread_mutex_lock(&spoons[first]);
        pthread_mutex_lock(&spoons[second]);

        printf("Student %d is eating dish %d with spoons %d and %d\n",
               id, dish, left, right);
        sleep(1);

        pthread_mutex_unlock(&spoons[second]);
        pthread_mutex_unlock(&spoons[first]);

        printf("Student %d finished eating dish %d\n", id, dish);

        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    pthread_t chef_thread, students[NUM_STUDENTS];

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);

    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_mutex_init(&spoons[i], NULL);
    }

    pthread_create(&chef_thread, NULL, chef, NULL);
    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_create(&students[i], NULL, student, (void*)(long)i);
    }

    pthread_join(chef_thread, NULL);
    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_join(students[i], NULL);
    }

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);
    pthread_mutex_destroy(&count_mutex);
    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_mutex_destroy(&spoons[i]);
    }

    printf("All dishes produced and consumed. Exiting.\n");
    return 0;
}
