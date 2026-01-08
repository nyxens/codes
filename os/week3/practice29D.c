#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int turn = 0;      
int shared_data = 0;     

void *process0(void *arg) {
    for (int i = 0; i < 5; i++) {
        while (turn != 0); 

        shared_data++;
        printf("Process 0 incremented shared_data = %d\n", shared_data);

        turn = 1;           
        sleep(1);
    }
    return NULL;
}

void *process1(void *arg) {
    for (int i = 0; i < 5; i++) {
        while (turn != 1);  

        shared_data++;
        printf("Process 1 incremented shared_data = %d\n", shared_data);

        turn = 0;       
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t t0, t1;

    pthread_create(&t0, NULL, process0, NULL);
    pthread_create(&t1, NULL, process1, NULL);

    pthread_join(t0, NULL);
    pthread_join(t1, NULL);

    return 0;
}
