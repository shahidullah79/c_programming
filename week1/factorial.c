/*
 * Week 1 Project 3: Factorial Calculator
 * Demonstrates: Functions, recursion, scope, parameter passing
 */

#include <stdio.h>

// Function declaration
long long factorial_iterative(int n);
long long factorial_recursive(int n);

int main() {
    int num;
    char choice;
    
    printf("=== Factorial Calculator ===\n");
    printf("Enter a non-negative integer: ");
    scanf("%d", &num);
    
    if (num < 0) {
        printf("Error: Factorial is not defined for negative numbers.\n");
        return 1;
    }
    
    if (num > 20) {
        printf("Warning: Result may overflow for numbers > 20.\n");
    }
    
    printf("\nChoose method:\n");
    printf("1. Iterative\n");
    printf("2. Recursive\n");
    printf("Enter choice (1 or 2): ");
    scanf(" %c", &choice);
    
    long long result;
    if (choice == '1') {
        result = factorial_iterative(num);
        printf("\n%d! (iterative) = %lld\n", num, result);
    } else if (choice == '2') {
        result = factorial_recursive(num);
        printf("\n%d! (recursive) = %lld\n", num, result);
    } else {
        printf("Invalid choice. Using iterative method.\n");
        result = factorial_iterative(num);
        printf("\n%d! = %lld\n", num, result);
    }
    
    return 0;
}

// Iterative implementation
long long factorial_iterative(int n) {
    long long result = 1;
    int i;
    
    for (i = 2; i <= n; i++) {
        result *= i;
    }
    
    return result;
}

// Recursive implementation
long long factorial_recursive(int n) {
    // Base case
    if (n == 0 || n == 1) {
        return 1;
    }
    
    // Recursive case
    return n * factorial_recursive(n - 1);
}
