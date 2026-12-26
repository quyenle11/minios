#include <stdio.h>
#include "process.h"

Process table[MAX_PROCS];
int count = 0;

int create_process(int burst){
    table[count].pid = count;
    table[count].state = READY;
    table[count].remaining = burst;
    count++;
    return table[count-1].pid;
}
void print_table(void){
    int i;
    for(i = 0;i <count; i++){
        printf("pid %d state %d remaining %d\n",
            table[i].pid, table[i].state, table[i].remaining);
    }

}