#include "process.h"
#include "scheduler.h"
#include "queue.h"
#include <stdio.h>
#include "workers.h"
void test_queue(void){
    int x;
    enqueue(10);
    enqueue(20);
    enqueue(30);
    while(dequeue(&x)){
        printf("%d\n", x);
    }
}


int main(void){
    create_process(5);
    create_process(3);
    run_all(2);
    print_table();
    test_queue();
    run_workers();
    return 0;
}