CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: lab3.exe compare.exe

lab3.exe: main.o deque.o sort.o fileio.o
	$(CC) -o lab3.exe main.o deque.o sort.o fileio.o

compare.exe: compare.o sort.o deque.o
	$(CC) -o compare.exe compare.o sort.o deque.o

main.o: main.c deque.h sort.h fileio.h
	$(CC) $(CFLAGS) -c main.c

deque.o: deque.c deque.h
	$(CC) $(CFLAGS) -c deque.c

sort.o: sort.c sort.h deque.h
	$(CC) $(CFLAGS) -c sort.c

fileio.o: fileio.c fileio.h deque.h
	$(CC) $(CFLAGS) -c fileio.c

compare.o: compare.c sort.h
	$(CC) $(CFLAGS) -c compare.c

clean:
	del /Q *.o lab3.exe compare.exe 2>nul

.PHONY: all clean