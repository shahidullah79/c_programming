# Makefile for Week 4 Memory Management
# Usage: make [target]

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = dynamic_memory memory_safety dynamic_array linked_list

.PHONY: all clean valgrind

all: $(TARGETS)

dynamic_memory: dynamic_memory.c
	$(CC) $(CFLAGS) -o dynamic_memory dynamic_memory.c

memory_safety: memory_safety.c
	$(CC) $(CFLAGS) -o memory_safety memory_safety.c

dynamic_array: dynamic_array.c
	$(CC) $(CFLAGS) -o dynamic_array dynamic_array.c

linked_list: linked_list.c
	$(CC) $(CFLAGS) -o linked_list linked_list.c

clean:
	rm -f $(TARGETS)

# Valgrind targets
valgrind-array: dynamic_array
	valgrind --leak-check=full --show-leak-kinds=all ./dynamic_array

valgrind-list: linked_list
	valgrind --leak-check=full --show-leak-kinds=all ./linked_list

valgrind-memory: dynamic_memory
	valgrind --leak-check=full --show-leak-kinds=all ./dynamic_memory
