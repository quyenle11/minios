#include "disk.h"
#include <string.h>

char disk[NUM_BLOCKS][BLOCK_SIZE];
int block_used[NUM_BLOCKS];


void disk_init(void){
    int i;
    for( i = 0; i< NUM_BLOCKS; i++ ){
        block_used[i] = 0;
    }
}

int alloc_block(void){
    int i;
    for(i = 0; i< NUM_BLOCKS; i++){
        if(!block_used[i]){
            block_used[i] = 1;
            return i;
        }
    }
    return -1;
}

void free_block(int b){
    block_used[b] = 0;
}

void write_block(int b, const char *data){
    memcpy(disk[b] ,data, BLOCK_SIZE);
}

void read_block(int b, char *out){
    memcpy(out, disk[b], BLOCK_SIZE);
}