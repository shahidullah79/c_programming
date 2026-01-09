CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = test_linked_list

all: $(TARGETS)

test_linked_list: test_linked_list.c linked_list_library.c
	$(CC) $(CFLAGS) -o test_linked_list test_linked_list.c linked_list_library.c

clean:
	rm -f $(TARGETS)
