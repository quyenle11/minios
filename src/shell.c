#include "shell.h"
#include "fs.h"
#include <stdio.h>
#include <string.h>

void shell_run(void){
    char line[128];
    char cmd[32];
    char arg[32];
    char text[64];
    char out[300];
    int f;
    fs_init();
    while(1){
        printf("> ");
        if(!fgets(line, sizeof(line), stdin))
            break;
    cmd[0] = '\0';
    arg[0] ='\0';
    text[0] = '\0';
    sscanf(line,"%s %s %s",cmd, arg, text);
    if (strcmp(cmd, "exit") == 0)
        break;
    else if (strcmp(cmd, "create")== 0)
        fs_create(arg);
    else if (strcmp(cmd, "ls")== 0)
        fs_list();
    else if (strcmp(cmd, "write")== 0){
        f = fs_find(arg);
        if (f >= 0)
            fs_write(f,text, strlen(text));
    }
    else if (strcmp(cmd, "cat")== 0){
        f = fs_find(arg);
        if(f >= 0){
            fs_read(f, out);
            printf("%s\n",out);
        }
    }
    else if (strcmp(cmd, "rm")==0){
        f = fs_find(arg);
        if(f >= 0){
            fs_delete(f);
        }
    }
    else
        printf("unknown: %s\n", line);
}
}