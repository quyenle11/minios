#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCS 8
typedef enum { READY, RUNNING, BLOCKED, DONE} State;

typedef struct{
    int pid;
    State state;
    int remaining;
}Process;

int create_process(int burst);
void print_table(void);
extern Process table[MAX_PROCS];
extern int count;
#endif
