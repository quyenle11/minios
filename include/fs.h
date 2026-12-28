#ifndef FS_H
#define FS_H

#define MAX_FILES 8
#define MAX_FILE_BLOCKS 4
#define MAX_LEN 16

typedef struct{
    char name[MAX_LEN];
    int size;
    int blocks[MAX_FILE_BLOCKS];
    int nblocks;
    int used;
}Inode;

void fs_init(void);
int fs_create(const char *name);
int fs_write(int f, const char *data, int len);
int fs_read(int f, char *out);
void fs_delete(int f);
void fs_list(void);
int fs_find(const char *name);
#endif