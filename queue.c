#include "queue.h"

int items[QUEUE_SIZE];
int head = 0;
int tail = 0;
int size = 0;

int enqueue(int item){
    if(size == QUEUE_SIZE)
        return 0;

    item[tail] = item;
    tail = (tail + 1) % QUEUE_SIZE;
    size++;
    return 1;

}
int dequeue(int *item){
    if(size == 0)
        return 0;
    *item = items[head];
    head = (head +1) % QUEUE_SIZE;
    size--;
    return 1;
    
}