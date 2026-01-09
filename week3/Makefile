# Makefile for Week 3 Pointer Exercises
# Usage: make [target]

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = pointer_basics pointer_arithmetic pointer_functions advanced_pointers pointer_exercises

.PHONY: all clean

all: $(TARGETS)

pointer_basics: pointer_basics.c
	$(CC) $(CFLAGS) -o pointer_basics pointer_basics.c

pointer_arithmetic: pointer_arithmetic.c
	$(CC) $(CFLAGS) -o pointer_arithmetic pointer_arithmetic.c

pointer_functions: pointer_functions.c
	$(CC) $(CFLAGS) -o pointer_functions pointer_functions.c

advanced_pointers: advanced_pointers.c
	$(CC) $(CFLAGS) -o advanced_pointers advanced_pointers.c

pointer_exercises: pointer_exercises.c
	$(CC) $(CFLAGS) -o pointer_exercises pointer_exercises.c

clean:
	rm -f $(TARGETS)

run-basics: pointer_basics
	./pointer_basics

run-arithmetic: pointer_arithmetic
	./pointer_arithmetic

run-functions: pointer_functions
	./pointer_functions

run-advanced: advanced_pointers
	./advanced_pointers

run-exercises: pointer_exercises
	./pointer_exercises
