#include "process.h"
#include "scheduler.h"

int main(void){
    create_process(5);
    create_process(3);
    run_all(2);
    print_table();
    return 0;
}