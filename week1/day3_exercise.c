/*
 * Day 3-4 Exercise: Control Flow Practice
 * Complete the exercises below
 */

#include <stdio.h>
#include <stdbool.h>

// Exercise 2.1: Grade Calculator
void grade_calculator() {
    int score;
    printf("\n=== Grade Calculator ===\n");
    printf("Enter score (0-100): ");
    scanf("%d", &score);
    
    if (score < 0 || score > 100) {
        printf("Invalid score!\n");
        return;
    }
    
    if (score >= 90) {
        printf("Grade: A\n");
    } else if (score >= 80) {
        printf("Grade: B\n");
    } else if (score >= 70) {
        printf("Grade: C\n");
    } else if (score >= 60) {
        printf("Grade: D\n");
    } else {
        printf("Grade: F\n");
    }
}

// Exercise 2.2: Prime Number Checker
bool is_prime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

void prime_checker() {
    int num;
    printf("\n=== Prime Number Checker ===\n");
    printf("Enter a number: ");
    scanf("%d", &num);
    
    if (is_prime(num)) {
        printf("%d is a prime number.\n", num);
    } else {
        printf("%d is not a prime number.\n", num);
    }
    
    printf("\nAll prime numbers up to %d:\n", num);
    for (int i = 2; i <= num; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

// Exercise 2.3: Pattern Printing
void print_pattern1(int rows) {
    printf("\n=== Pattern 1 ===\n");
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void print_pattern2(int rows) {
    printf("\n=== Pattern 2 ===\n");
    for (int i = 1; i <= rows; i++) {
        // Print spaces
        for (int j = 1; j <= rows - i; j++) {
            printf(" ");
        }
        // Print stars
        for (int j = 1; j <= 2 * i - 1; j++) {
            printf("*");
        }
        printf("\n");
    }
}

// Exercise 2.4: Menu-Driven Program
void menu_driven() {
    int choice;
    double num1, num2, result;
    
    printf("\n=== Menu-Driven Calculator ===\n");
    
    do {
        printf("\n1. Add\n");
        printf("2. Subtract\n");
        printf("3. Multiply\n");
        printf("4. Divide\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= 4) {
            printf("Enter first number: ");
            scanf("%lf", &num1);
            printf("Enter second number: ");
            scanf("%lf", &num2);
        }
        
        switch (choice) {
            case 1:
                result = num1 + num2;
                printf("Result: %.2f\n", result);
                break;
            case 2:
                result = num1 - num2;
                printf("Result: %.2f\n", result);
                break;
            case 3:
                result = num1 * num2;
                printf("Result: %.2f\n", result);
                break;
            case 4:
                if (num2 != 0) {
                    result = num1 / num2;
                    printf("Result: %.2f\n", result);
                } else {
                    printf("Error: Division by zero!\n");
                }
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);
}

int main() {
    int exercise;
    
    printf("=== Control Flow Exercises ===\n");
    printf("1. Grade Calculator\n");
    printf("2. Prime Number Checker\n");
    printf("3. Pattern Printing\n");
    printf("4. Menu-Driven Calculator\n");
    printf("Enter exercise number (1-4): ");
    scanf("%d", &exercise);
    
    switch (exercise) {
        case 1:
            grade_calculator();
            break;
        case 2:
            prime_checker();
            break;
        case 3:
            printf("Enter number of rows: ");
            int rows;
            scanf("%d", &rows);
            print_pattern1(rows);
            print_pattern2(rows);
            break;
        case 4:
            menu_driven();
            break;
        default:
            printf("Invalid exercise number!\n");
    }
    
    return 0;
}
