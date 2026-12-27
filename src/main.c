#include "process.h"
#include "scheduler.h"
#include "queue.h"
#include <stdio.h>
#include "workers.h"
#include "memory.h"
#include "paging.h"
#include "fs.h"
#include <string.h>
void test_paging(void)
{
    int pages[] = {0, 1, 2, 3, 4, 0};
    int i;
    paging_init();
    for (i = 0; i < 6; i++)
        printf("page %d -> %d\n", pages[i], access_address(pages[i] * PAGE_SIZE));
    printf("faults %d\n", faults);
}

void test_fs(void)
{   
    char out[300];
    char big[100];
    memset(big, 'a', 100);
    int f;
    fs_init();
    f = fs_create("notes");
    fs_write(f, big, 100);
    fs_read(f, out);
    printf("%s\n", out);
}
int main(void){
    test_fs();
    return 0;
    
}