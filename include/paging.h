#ifndef PAGING_H
#define PAGING_H


#define PAGE_SIZE 256
#define NUM_PAGES 8
#define NUM_FRAMES 4

void paging_init(void);
int translate(int vaddr);
extern int faults;
int access_address(int vaddr);

#endif