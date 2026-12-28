# Mini OS Simulator

A small operating-system simulator written in C. It runs as a normal program (not a bootable kernel) and models the core pieces of an OS, one module per file.

## Build and run

```
make
./minios
```

`make clean` removes the binary and object files. Requires `gcc` and `make`.

## Project layout

```
include/   header files (.h)
src/       source files (.c)
build/     object files (generated)
Makefile
```

## Modules

| Module | Files | What it does |
|---|---|---|
| Processes | `process.c` | Process table with states READY, RUNNING, BLOCKED, DONE |
| Scheduler | `scheduler.c` | Round-robin scheduling with a time quantum |
| Queue | `queue.c` | Thread-safe circular buffer using a mutex and condition variables |
| Workers | `workers.c` | Producer and consumer threads that share the queue |
| Memory | `memory.c` | First-fit allocator with block splitting and merging of free blocks |
| Paging | `paging.c` | Virtual to physical address translation, page faults, FIFO page replacement |
| Disk | `disk.c` | Fixed-size disk blocks with free-block tracking |
| File system | `fs.c` | Inode table with create, write, read, delete, list and find |
| Shell | `shell.c` | Command prompt that drives the file system |

## Shell commands

| Command | Description |
|---|---|
| `create <name>` | Create an empty file |
| `write <name> <word>` | Write one word into a file |
| `cat <name>` | Print a file's contents |
| `ls` | List files with their sizes in bytes |
| `rm <name>` | Delete a file and free its blocks |
| `exit` | Quit the shell |

Example session:

```
> create a
> write a hello
> cat a
hello
> ls
a 5
> rm a
> exit
```

## Testing

The shell drives the file system. The process, scheduler, queue, memory and paging modules are built and linked, but have no commands yet.

## How the file system works

- The disk is 16 blocks of 64 bytes each.
- A file is an inode: a name, a size and a list of up to 4 block numbers.
- Writing splits the data into block-sized chunks and stores each in a free block.
- Reading follows the inode's block list and copies the chunks back in order.
- Deleting frees the file's blocks and its inode slot.

## Limits

- At most 8 files, with names up to 15 characters.
- A file holds at most 4 blocks (256 bytes).
- `write` takes a single word, and each file can be written once.
- There is no bounds checking on a full disk or too many blocks.
