#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5

pthread_mutex_t tools[N];
volatile int turn = 0;

void lock_tool(int tool_id) {
    pthread_mutex_lock(&tools[tool_id]);
}

void unlock_tool(int tool_id) {
    pthread_mutex_unlock(&tools[tool_id]);
}

void *robot(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % N;

    for (int i = 0; i < 3; i++) {
        while ((turn % 2) != (id % 2)) {

            usleep(1000);
        }

        int first = left < right ? left : right;
        int second = left < right ? right : left;

        lock_tool(first);
        lock_tool(second);

        printf("Robot %d operating with tools %d and %d at turn %d\n", id, left, right, turn);
        sleep(1); 

        unlock_tool(second);
        unlock_tool(first);

        printf("Robot %d finished operation at turn %d\n", id, turn);

        turn++;

        sleep(1); 
    }

    return NULL;
}

int main() {
    pthread_t robots[N];
    int ids[N];

    for (int i = 0; i < N; i++) {
        pthread_mutex_init(&tools[i], NULL);
        ids[i] = i;
    }

    for (int i = 0; i < N; i++)
        pthread_create(&robots[i], NULL, robot, &ids[i]);

    for (int i = 0; i < N; i++)
        pthread_join(robots[i], NULL);

    for (int i = 0; i < N; i++)
        pthread_mutex_destroy(&tools[i]);

    return 0;
}
