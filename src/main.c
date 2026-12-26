#include "process.h"
#include "scheduler.h"
#include "queue.h"
#include <stdio.h>
#include "workers.h"
#include "memory.h"


void test_memory(void)
{
    int a;
    int b;
    int c;
    int d;
    mem_init();
    a = mem_alloc(100);
    b = mem_alloc(200);
    c = mem_alloc(300);
    mem_free(b);
    print_memory();
    d = mem_alloc(150);
    print_memory();
    mem_free(a);
    mem_free(c);
    mem_free(d);
    print_memory();
}

int main(void){
    test_memory();
    return 0;
    
}