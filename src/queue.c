#include "queue.h"
#include <pthread.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;

int items[QUEUE_SIZE];
int head = 0;
int tail = 0;
int size = 0;

int enqueue(int item)
{
    pthread_mutex_lock(&lock);
    if (size == QUEUE_SIZE) {
        pthread_mutex_unlock(&lock);
        return 0;
    }
    items[tail] = item;
    tail = (tail + 1) % QUEUE_SIZE;
    size++;
    pthread_mutex_unlock(&lock);
    return 1;
}

int dequeue(int *item){
    pthread_mutex_lock(&lock);
    if(size == 0){
        pthread_mutex_unlock(&lock);
        return 0;
    }
    *item = items[head];
    head = (head +1) % QUEUE_SIZE;
    size--;
    pthread_mutex_unlock(&lock);
    return 1;
    
}
void enqueue_wait(int item)
{
    pthread_mutex_lock(&lock);
    while (size == QUEUE_SIZE)
        pthread_cond_wait(&not_full, &lock);
    items[tail] = item;
    tail = (tail + 1) % QUEUE_SIZE;
    size++;
    pthread_cond_signal(&not_empty);
    pthread_mutex_unlock(&lock);
}

int dequeue_wait(void)
{
    int item;
    pthread_mutex_lock(&lock);
    while (size == 0)
        pthread_cond_wait(&not_empty, &lock);
    item = items[head];
    head = (head + 1) % QUEUE_SIZE;
    size--;
    pthread_cond_signal(&not_full);
    pthread_mutex_unlock(&lock);
    return item;
}