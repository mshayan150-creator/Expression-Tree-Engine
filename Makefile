# CIS*2520 F26 Assignment 2 - Makefile
# "make" builds both programs in this folder: A2Tree (Question 1) and
# A2Heap (Question 2). "make A2Tree" builds only A2Tree.
# Complete the three TODO items below. Every command line in a rule must
# start with a TAB (not spaces). Do not change the compiler or the flags.

CC = clang
CFLAGS = -std=c99 -Wall -pedantic

all: A2Tree A2Heap

# Question 1: these rules are done for you, as an example.
A2Tree: A2Tree.o A2Tree_functions.o
	$(CC) $(CFLAGS) -o A2Tree A2Tree.o A2Tree_functions.o

A2Tree.o: A2Tree.c A2Tree.h
	$(CC) $(CFLAGS) -c A2Tree.c

A2Tree_functions.o: A2Tree_functions.c A2Tree.h
	$(CC) $(CFLAGS) -c A2Tree_functions.c

# Question 2
A2Heap: A2Heap.o A2Heap_functions.o
	$(CC) $(CFLAGS) -o A2Heap A2Heap.o A2Heap_functions.o

A2Heap.o: A2Heap.c A2Heap.h
	$(CC) $(CFLAGS) -c A2Heap.c

A2Heap_functions.o: A2Heap_functions.c A2Heap.h
	$(CC) $(CFLAGS) -c A2Heap_functions.c

clean:
	rm -f A2Tree.o A2Tree_functions.o A2Heap.o A2Heap_functions.o A2Tree A2Heap

.PHONY: all clean
