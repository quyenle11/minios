#include <stdio.h>
#include <pthread.h>
#include "queue.h"
#include "workers.h"

void *producer(void *arg){
    int i;
    for(i = 1; i<21 ; i++){
        enqueue_wait(i);
    }
    return NULL;

}
void *consumer(void *arg)
{
    int i;
    for (i = 0; i < 20; i++)
        printf("got %d\n",dequeue_wait());
    return NULL;
}
void run_workers(void){
    pthread_t p;
    pthread_t c;    
    pthread_create(&p,NULL,producer,NULL);
    pthread_create(&c,NULL,consumer,NULL);
    pthread_join(p,NULL);
    pthread_join(c,NULL);
}