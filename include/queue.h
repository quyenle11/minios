#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_SIZE 8

int enqueue(int item);
int dequeue(int *item);
void enqueue_wait(int item);
int dequeue_wait(void);
#endif