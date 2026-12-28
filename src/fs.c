#include <string.h>
#include "fs.h"
#include "disk.h"
#include <stdio.h>
Inode inodes[MAX_FILES];

void fs_init(void){
    int i;
    disk_init();
    for(i = 0; i < MAX_FILES; i++){
        inodes[i].used = 0;
    }
}

int fs_create(const char *name){
    int i;
    for(i = 0 ; i< MAX_FILES; i++){
        if(!inodes[i].used){
            strcpy(inodes[i].name,name);
            inodes[i].size = 0;
            inodes[i].nblocks =0;
            inodes[i].used = 1;
            return i;
        }
    }
    return -1;
}

int fs_write(int f, const char *data, int len){
    int written = 0;
    char buf[BLOCK_SIZE];
    while(written< len){
        int b = alloc_block();
        int n = len - written;
        if(n > BLOCK_SIZE)
            n = BLOCK_SIZE;
        memset(buf,0,BLOCK_SIZE);
        memcpy(buf, data + written, n);
        write_block(b,buf);
        inodes[f].blocks[inodes[f].nblocks] = b;
        inodes[f].nblocks++;
        written += n;
    }
    inodes[f].size = len;
    return written;
}
int fs_read(int f, char *out){
    int i;
    int copied = 0;
    char buf[BLOCK_SIZE];
    for(i = 0; i< inodes[f].nblocks; i++){
        int n = inodes[f].size - copied;
        read_block(inodes[f].blocks[i], buf);
        if(n > BLOCK_SIZE)
            n = BLOCK_SIZE;
        memcpy(out + copied, buf, n);
        copied += n;
    }
    out[copied] = '\0';
    return copied;
}

void fs_delete(int f){
    int i;
    for(i = 0; i< inodes[f].nblocks; i++){
        free_block(inodes[f].blocks[i]);
    }
    inodes[f].nblocks = 0;
    inodes[f].size = 0;
    inodes[f].used =0;
}

void fs_list(void){
    int i;
    for ( i = 0; i< MAX_FILES; i++)
        if (inodes[i].used)
            printf("%s %d \n", inodes[i].name, inodes[i].size);
}

int fs_find(const char *name)
{
    int i;
    for (i = 0; i < MAX_FILES; i++)
        if (inodes[i].used && strcmp(inodes[i].name, name) == 0)
            return i;
    return -1;
}