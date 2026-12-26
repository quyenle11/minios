#include <stdio.h>
#include "scheduler.h"

void run_for(Process *p, int quantam){
    int ticks = quantam;
    if(p->remaining < quantam)
        ticks = p->remaining;
    p->state = RUNNING;
    printf("pid %d runs for %d\n", p->pid, ticks);
    p->remaining = p->remaining - ticks;
    if(p->remaining == 0)
        p->state = DONE;
    else
        p->state = READY;
}
int all_done(void){
    int i;
    for(i = 0; i < count; i++){
        if(table[i].state!=DONE)
            return 0;
    }
    return 1;
}
void run_all(int quantam){
    int i;
    while(!all_done()){
        for(i = 0; i < count; i++ ){
            if(table[i].state == READY){
                run_for(&table[i], quantam);
            }
        }
            
    }
}