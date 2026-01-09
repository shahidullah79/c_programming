# Makefile for Week 1 Projects
# Usage: make [target]
# Example: make calculator
#          make all
#          make clean

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = calculator guessing_game factorial temperature_converter text_processor

.PHONY: all clean

all: $(TARGETS)

calculator: calculator.c
	$(CC) $(CFLAGS) -o calculator calculator.c

guessing_game: guessing_game.c
	$(CC) $(CFLAGS) -o guessing_game guessing_game.c

factorial: factorial.c
	$(CC) $(CFLAGS) -o factorial factorial.c

temperature_converter: temperature_converter.c
	$(CC) $(CFLAGS) -o temperature_converter temperature_converter.c

text_processor: text_processor.c
	$(CC) $(CFLAGS) -o text_processor text_processor.c

clean:
	rm -f $(TARGETS)

run-calculator: calculator
	./calculator

run-guessing: guessing_game
	./guessing_game

run-factorial: factorial
	./factorial

run-temp: temperature_converter
	./temperature_converter

run-text: text_processor
	./text_processor
