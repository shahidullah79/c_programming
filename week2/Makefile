# Makefile for Week 2 Projects
# Usage: make [target]
# Example: make text_analyzer
#          make all
#          make clean

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = text_analyzer word_counter string_utils matrix_calculator palindrome_checker

.PHONY: all clean

all: $(TARGETS)

text_analyzer: text_analyzer.c
	$(CC) $(CFLAGS) -o text_analyzer text_analyzer.c

word_counter: word_counter.c
	$(CC) $(CFLAGS) -o word_counter word_counter.c

string_utils: string_utils.c
	$(CC) $(CFLAGS) -o string_utils string_utils.c

matrix_calculator: matrix_calculator.c
	$(CC) $(CFLAGS) -o matrix_calculator matrix_calculator.c

palindrome_checker: palindrome_checker.c
	$(CC) $(CFLAGS) -o palindrome_checker palindrome_checker.c

clean:
	rm -f $(TARGETS)

run-analyzer: text_analyzer
	./text_analyzer

run-counter: word_counter
	./word_counter

run-utils: string_utils
	./string_utils

run-matrix: matrix_calculator
	./matrix_calculator

run-palindrome: palindrome_checker
	./palindrome_checker
