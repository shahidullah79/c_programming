/*
 * Week 1 Project 2: Number Guessing Game
 * Demonstrates: Control flow (if/else, loops), random numbers, user input
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int secret_number, guess, attempts = 0;
    const int MAX_ATTEMPTS = 7;
    const int MIN = 1;
    const int MAX = 100;
    
    // Seed random number generator
    srand(time(NULL));
    secret_number = rand() % MAX + MIN;
    
    printf("=== Number Guessing Game ===\n");
    printf("I'm thinking of a number between %d and %d.\n", MIN, MAX);
    printf("You have %d attempts to guess it!\n\n", MAX_ATTEMPTS);
    
    // Game loop
    while (attempts < MAX_ATTEMPTS) {
        printf("Attempt %d/%d: Enter your guess: ", attempts + 1, MAX_ATTEMPTS);
        scanf("%d", &guess);
        attempts++;
        
        if (guess == secret_number) {
            printf("\nCongratulations! You guessed it in %d attempt(s)!\n", attempts);
            printf("The number was %d.\n", secret_number);
            return 0;
        } else if (guess < secret_number) {
            printf("Too low! ");
        } else {
            printf("Too high! ");
        }
        
        // Give hint about remaining attempts
        if (attempts < MAX_ATTEMPTS) {
            printf("Try again.\n");
        }
    }
    
    printf("\nGame Over! You've used all %d attempts.\n", MAX_ATTEMPTS);
    printf("The secret number was %d.\n", secret_number);
    
    return 0;
}
