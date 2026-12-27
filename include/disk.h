#ifndef DISK_H
#define DISK_H

#define BLOCK_SIZE 64
#define NUM_BLOCKS 16

void disk_init(void);
int alloc_block(void);
void free_block(int b);
void write_block(int b, const char *data);
void read_block(int b, char *out);

#endif