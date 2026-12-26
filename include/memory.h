#ifndef MEMORY_H
#define MEMORY_H

#define MEM_SIZE 1024
#define MAX_BLOCKS 32
typedef struct{
    int start;
    int size;
    int used;
}Block;

void mem_init(void);
void print_memory(void);
int mem_alloc(int size);
void mem_free(int addr);
#endif