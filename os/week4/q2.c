#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
int turn = 0;
int logfile = 0;
void *clerkA(void *arg) {
    for (int i = 0; i < 5; i++) {
    while (turn != 0);
    logfile++;
    printf("Clerk A has produced now queue = %d\n", logfile);
    turn = 1;
    sleep(1);
    }
    return NULL;
}
void *clerkB(void *arg) {
    for (int i = 0; i < 5; i++) {
    while (turn != 1);
    logfile--;
    printf("Clerk B has consumed now queue = %d\n", logfile);
    turn = 0;
    sleep(1);
    }
    return NULL;
}
int main() {
    pthread_t t0, t1;
    pthread_create(&t0, NULL, clerkA, NULL);
    pthread_create(&t1, NULL, clerkB, NULL);
    pthread_join(t0, NULL);
    pthread_join(t1, NULL);
    return 0;
}