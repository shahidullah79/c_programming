/*
 * Day 5-6 Exercise: Functions and Recursion Practice
 * Complete the exercises below
 */

#include <stdio.h>

// Global variable example
int global_counter = 0;

// Exercise 3.1: Function Basics

// Find maximum of two numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Find minimum of three numbers
int min(int a, int b, int c) {
    int min_val = a;
    if (b < min_val) min_val = b;
    if (c < min_val) min_val = c;
    return min_val;
}

// Check if number is positive, negative, or zero
void check_number(int n) {
    if (n > 0) {
        printf("%d is positive\n", n);
    } else if (n < 0) {
        printf("%d is negative\n", n);
    } else {
        printf("%d is zero\n", n);
    }
}

// Calculate power (base^exponent)
long long power(int base, int exponent) {
    long long result = 1;
    for (int i = 0; i < exponent; i++) {
        result *= base;
    }
    return result;
}

// Exercise 3.2: Scope Practice
void scope_demo() {
    int local_var = 10;
    static int static_var = 0;  // Static variable retains value
    
    static_var++;
    global_counter++;
    
    printf("Local variable: %d\n", local_var);
    printf("Static variable: %d\n", static_var);
    printf("Global counter: %d\n", global_counter);
}

// Exercise 3.3: Recursive Functions

// Fibonacci sequence
long long fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Sum of digits
int sum_digits(int n) {
    if (n == 0) {
        return 0;
    }
    return (n % 10) + sum_digits(n / 10);
}

// Greatest Common Divisor (Euclidean algorithm)
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Reverse a number
int reverse_number(int n) {
    static int reversed = 0;
    if (n == 0) {
        int temp = reversed;
        reversed = 0;  // Reset for next call
        return temp;
    }
    reversed = reversed * 10 + (n % 10);
    return reverse_number(n / 10);
}

// Exercise 3.4: Function Overloading Simulation
int add_int(int a, int b) {
    return a + b;
}

float add_float(float a, float b) {
    return a + b;
}

double add_double(double a, double b) {
    return a + b;
}

int main() {
    int choice;
    
    printf("=== Functions and Recursion Exercises ===\n");
    printf("1. Function Basics (max, min, check_number, power)\n");
    printf("2. Scope Demonstration\n");
    printf("3. Recursive Functions\n");
    printf("4. Type-specific Functions\n");
    printf("Enter choice (1-4): ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1: {
            int a, b, c;
            printf("Enter two numbers for max: ");
            scanf("%d %d", &a, &b);
            printf("Max: %d\n", max(a, b));
            
            printf("Enter three numbers for min: ");
            scanf("%d %d %d", &a, &b, &c);
            printf("Min: %d\n", min(a, b, c));
            
            printf("Enter a number to check: ");
            scanf("%d", &a);
            check_number(a);
            
            printf("Enter base and exponent: ");
            scanf("%d %d", &a, &b);
            printf("%d^%d = %lld\n", a, b, power(a, b));
            break;
        }
        case 2:
            printf("\nCalling scope_demo() multiple times:\n");
            for (int i = 0; i < 3; i++) {
                printf("Call %d:\n", i + 1);
                scope_demo();
            }
            break;
        case 3: {
            int n;
            printf("Enter a number for Fibonacci: ");
            scanf("%d", &n);
            printf("Fibonacci(%d) = %lld\n", n, fibonacci(n));
            
            printf("Enter a number for sum of digits: ");
            scanf("%d", &n);
            printf("Sum of digits of %d = %d\n", n, sum_digits(n));
            
            int a, b;
            printf("Enter two numbers for GCD: ");
            scanf("%d %d", &a, &b);
            printf("GCD(%d, %d) = %d\n", a, b, gcd(a, b));
            
            printf("Enter a number to reverse: ");
            scanf("%d", &n);
            printf("Reverse of %d = %d\n", n, reverse_number(n));
            break;
        }
        case 4: {
            int a, b;
            float x, y;
            double p, q;
            
            printf("Enter two integers: ");
            scanf("%d %d", &a, &b);
            printf("add_int: %d\n", add_int(a, b));
            
            printf("Enter two floats: ");
            scanf("%f %f", &x, &y);
            printf("add_float: %.2f\n", add_float(x, y));
            
            printf("Enter two doubles: ");
            scanf("%lf %lf", &p, &q);
            printf("add_double: %.2lf\n", add_double(p, q));
            break;
        }
        default:
            printf("Invalid choice!\n");
    }
    
    return 0;
}
