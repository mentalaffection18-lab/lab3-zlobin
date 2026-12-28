CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: lab3

lab3: main.o queue.o sort.o fileio.o
	$(CC) $(CFLAGS) -o lab3 main.o queue.o sort.o fileio.o

bench: bench.o queue.o sort.o fileio.o
	$(CC) $(CFLAGS) -o bench bench.o queue.o sort.o fileio.o

gen: gen.o
	$(CC) $(CFLAGS) -o gen gen.o

main.o: main.c queue.h sort.h fileio.h
	$(CC) $(CFLAGS) -c main.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c

sort.o: sort.c sort.h queue.h
	$(CC) $(CFLAGS) -c sort.c

fileio.o: fileio.c fileio.h queue.h
	$(CC) $(CFLAGS) -c fileio.c

bench.o: bench.c queue.h sort.h fileio.h
	$(CC) $(CFLAGS) -c bench.c

gen.o: gen.c
	$(CC) $(CFLAGS) -c gen.c

tests: gen
	./gen

clean:
	rm -f *.o lab3 bench gen lab3.exe bench.exe gen.exe