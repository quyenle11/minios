minios: main.o process.o scheduler.o
	gcc -Wall -o minios main.o process.o scheduler.o

main.o: main.c process.h
	gcc -Wall -c main.c

process.0: process.c process.h
	gcc -Wall -c process.c

clean:
	rm -f minios *.o