CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = student_record_system

all: $(TARGETS)

student_record_system: student_record_system.c
	$(CC) $(CFLAGS) -o student_record_system student_record_system.c

clean:
	rm -f $(TARGETS) students.dat
