#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#define N 5
pthread_mutex_t tools[N];
int turn = 0;
void* robot(void* arg) {
    int id = *(int*)arg;
    int left = id;
    int right = (id + 1) % N;
    for (int i = 0; i < 3; i++) {
        while (turn != (id % 2)) usleep(1000);
        pthread_mutex_lock(&tools[left]);
        pthread_mutex_lock(&tools[right]);
        printf("Robot %d is operating with tools %d and %d\n", id, left, right);
        usleep(50000);
        pthread_mutex_unlock(&tools[right]);
        pthread_mutex_unlock(&tools[left]);
        printf("Robot %d finished operation\n", id);
        usleep(10000);
    }
    return NULL;
}
int main() {
    pthread_t robots[N];
    int ids[N];
    for (int i = 0; i < N; i++)
        pthread_mutex_init(&tools[i], NULL);
    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&robots[i], NULL, robot, &ids[i]);
    }
    for (int t = 0; t < 6; t++) {
        sleep(1);
        turn = 1 - turn;
    }
    for (int i = 0; i < N; i++)
        pthread_join(robots[i], NULL);
    for (int i = 0; i < N; i++)
        pthread_mutex_destroy(&tools[i]);
    return 0;
}