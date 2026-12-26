minios: main.o process.o scheduler.o queue.o workers.o
	gcc -Wall -pthread -o minios main.o process.o scheduler.o queue.o workers.o

main.o: main.c process.h
	gcc -Wall -c main.c

process.0: process.c process.h
	gcc -Wall -c process.c

queue.o: queue.c queue.h
	gcc -Wall -c queue.c

clean:
	rm -f minios *.o