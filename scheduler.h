#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

void run_for(Process *p, int quantam);
int all_done(void);
void run_all(int quantam);
#endif