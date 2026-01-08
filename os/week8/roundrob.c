#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#define MAX_THREADS 5
#define STACK_SIZE 8192
typedef struct{
    ucontext_t context;
    int active;
}Thread;
typedef struct{
    int locked;
}mythread_mutex_t;
Thread threads[MAX_THREADS];
int total_threads = 0;
int current_thread = 0;
ucontext_t main_context;
void mythread_mutex_init(mythread_mutex_t *m){
    m->locked = 0;
}
void mythread_mutex_lock(mythread_mutex_t *m){
    while(__sync_lock_test_and_set(&m->locked,1)){
    }
}
void mythread_mutex_unlock(mythread_mutex_t *m){
    __sync_lock_release(&m->locked);
}
void mythread_yield();
void mythread_create(void (*func)(void)){
    if (total_threads >= MAX_THREADS) 
        return;
    getcontext(&threads[total_threads].context);
    threads[total_threads].context.uc_stack.ss_sp = malloc(STACK_SIZE);
    threads[total_threads].context.uc_stack.ss_size = STACK_SIZE;
    threads[total_threads].context.uc_link = NULL;
    threads[total_threads].active = 1;
    makecontext(&threads[total_threads].context, func, 0);
    total_threads++;
}
void mythread_yield(){
    int prev = current_thread;
    int count = 0;
    do {
        current_thread = (current_thread + 1) % total_threads;
        count++;
        if(count > total_threads) {
            setcontext(&main_context);
        }
    } while (!threads[current_thread].active);
    swapcontext(&threads[prev].context, &threads[current_thread].context);
}
void mythread_exit(){
    threads[current_thread].active = 0;
    mythread_yield();
}
void mythread_start() {
    if(total_threads == 0) 
        return;
    getcontext(&main_context);
    swapcontext(&main_context,&threads[0].context);
}
int a = 10, b = 5; 
int c = 20, d = 4;
mythread_mutex_t lock;
void thread_add() {
    mythread_mutex_lock(&lock);
    printf("Thread 1: [Cycle 1] Addition %d + %d = %d\n", a, b, a + b);
    mythread_mutex_unlock(&lock);
    mythread_yield();
    mythread_mutex_lock(&lock);
    printf("Thread 1: [Cycle 2] Addition %d + %d = %d\n", c, d, c + d);
    mythread_mutex_unlock(&lock);
    mythread_exit();
}
void thread_sub() {
    mythread_mutex_lock(&lock);
    printf("Thread 2: [Cycle 1] Subtraction %d - %d = %d\n", a, b, a - b);
    mythread_mutex_unlock(&lock);
    mythread_yield();
    mythread_mutex_lock(&lock);
    printf("Thread 2: [Cycle 2] Subtraction %d - %d = %d\n", c, d, c - d);
    mythread_mutex_unlock(&lock);
    mythread_exit();
}
void thread_mul() {
    mythread_mutex_lock(&lock);
    printf("Thread 3: [Cycle 1] Multiplication %d * %d = %d\n", a, b, a * b);
    mythread_mutex_unlock(&lock);
    mythread_yield();
    mythread_mutex_lock(&lock);
    printf("Thread 3: [Cycle 2] Multiplication %d * %d = %d\n", c, d, c * d);
    mythread_mutex_unlock(&lock);
    mythread_exit();
}
void thread_div() {
    mythread_mutex_lock(&lock);
    if (b != 0)
        printf("Thread 4: [Cycle 1] Division %d / %d = %d\n", a, b, a / b);
    else
        printf("Thread 4: [Cycle 1] Division by zero error!\n");
    mythread_mutex_unlock(&lock);
    mythread_yield();
    mythread_mutex_lock(&lock);
    if (d != 0)
        printf("Thread 4: [Cycle 2] Division %d / %d = %d\n", c, d, c / d);
    else
    printf("Thread 4: [Cycle 2] Division by zero error!\n");
    mythread_mutex_unlock(&lock);
    mythread_exit();
}
int main() {
    mythread_mutex_init(&lock);
    printf("Main: Creating arithmetic threads...\n");
    mythread_create(thread_add);
    mythread_create(thread_sub);
    mythread_create(thread_mul);
    mythread_create(thread_div);
    printf("\nMain: Starting threads (Round Robin Scheduling)...\n\n");
    mythread_start();
    printf("\nMain: All threads finished execution.\n");
    return 0;
}