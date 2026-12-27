#include "paging.h"

int page_table[NUM_PAGES];
int frame_used[NUM_FRAMES];
int frame_page[NUM_FRAMES];
int faults  = 0;
int next_victim = 0;

int find_free_frame(void){
    int i;
    for(i = 0; i< NUM_FRAMES; i++){
        if(!frame_used[i])
            return i;
    }
    return -1;
}

void paging_init(void){
    int i;
    for (i = 0; i< NUM_PAGES; i++){
        page_table[i] = -1;
    }
}

int translate(int vaddr){
    int page = vaddr/ PAGE_SIZE;
    int offset = vaddr % PAGE_SIZE;
    int frame = page_table[page];
    if(frame == -1)
        return -1;
    return frame * PAGE_SIZE + offset;
}

int evict_frame(void){
    int frame = next_victim;
    page_table[frame_page[frame]]= -1;
    next_victim = (next_victim +1) % NUM_FRAMES;
    return frame;
}

int access_address(int vaddr){
    int phys = translate(vaddr);
    int page = vaddr / PAGE_SIZE;
    int frame;
    if(phys == -1){
        frame = find_free_frame();
        if(frame == -1) 
            frame = evict_frame();
        faults++;
        page_table[page] = frame;
        frame_page[frame] = page;
        frame_used[frame] =1;
        phys = translate(vaddr);
    }
    return phys;
}