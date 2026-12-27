#include "process.h"
#include "scheduler.h"
#include "queue.h"
#include <stdio.h>
#include "workers.h"
#include "memory.h"
#include "paging.h"

void test_paging(void)
{
    int pages[] = {0, 1, 2, 3, 4, 0};
    int i;
    paging_init();
    for (i = 0; i < 6; i++)
        printf("page %d -> %d\n", pages[i], access_address(pages[i] * PAGE_SIZE));
    printf("faults %d\n", faults);
}

int main(void){
    test_paging();
    return 0;
    
}