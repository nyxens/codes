#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int turn = 0;      
int product = 0;     

void *producer(void *arg) {
    for (int i = 0; i < 5; i++) {
        while (turn != 0); 

        product++;
        printf("log : Producer produced product  = %d\n", product);

        turn = 1;           
        sleep(1);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < 5; i++) {
        while (turn != 1);  

        product--;
        printf("log : consumer cinsumed product = %d\n", product);

        turn = 0;       
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t t0, t1;

    pthread_create(&t0, NULL, producer, NULL);
    pthread_create(&t1, NULL, consumer, NULL);

    pthread_join(t0, NULL);
    pthread_join(t1, NULL);

    return 0;
}
