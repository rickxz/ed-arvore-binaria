# Herick Victor Rodrigues | SC3038904
CC = gcc
CFLAGS = -Wall -Wextra

all: main_program

main_program: main.o binary_tree.o
	$(CC) $(CFLAGS) -o main_program main.o binary_tree.o

main.o: main.c binary_tree.h
	$(CC) $(CFLAGS) -c -o main.o main.c

binary_tree.o: binary_tree.c binary_tree.h
	$(CC) $(CFLAGS) -c -o binary_tree.o binary_tree.c

test: main_program
	for t in tests/*.in; do ./main_program < $$t | diff - $${t%.in}.out && echo "$$t ok"; done

clear:
	rm -f main_program *.o
