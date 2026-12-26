#include <stdio.h>
#include "memory.h"

Block blocks[MAX_BLOCKS];
int nblocks = 0;

void mem_init(void){
    blocks[0].start = 0;
    blocks[0].size = MEM_SIZE;
    blocks[0].used = 0;
    nblocks = 1;
}
void split_block(int i, int size){
    int j;
    for(j = nblocks; j>i+1;j--){
        blocks[j] = blocks[j-1];
    }
    blocks[i + 1].start = blocks[i].start + size;
    blocks[i + 1].size = blocks[i].size - size;
    blocks[i + 1].used = 0;
    blocks[i].size = size;
    nblocks++;
}
int mem_alloc(int size){
    int i;
    for (i = 0; i< nblocks  ; i++){
        if(!blocks[i].used && blocks[i].size >= size){
            if(blocks[i].size >size)
                split_block(i, size);
            blocks[i].used = 1;
            return blocks[i].start;
        }
    }
    return -1;
}



void merge_free(void){
    int i = 0;
    int j;
    while(i < nblocks -1){
        if(!blocks[i].used && !blocks[i+1].used){
            blocks[i].size = blocks[i].size + blocks[i +1 ].size;
            for(j = i + 1;j < nblocks -1; j++){
                blocks[j] = blocks[j + 1];
            }
            nblocks--;
        }else 
            i++;
    }
}

void mem_free(int addr){
    int i;
    for(i = 0; i<nblocks; i++){
        if(blocks[i].start == addr){
            blocks[i].used = 0;
        }
    }
    merge_free();
}

void print_memory(void){

    int i;
    for (i = 0; i<nblocks; i++){
        printf("[%d, %d) %s\n", blocks[i].start,
               blocks[i].start + blocks[i].size,
               blocks[i].used ? "used" : "free");
    }
}
