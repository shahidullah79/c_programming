/*
 * Day 1-2 Exercise: Data Types and Operators Practice
 * Complete the exercises below
 */

#include <stdio.h>

int main() {
    // Exercise 1: Print sizes of all data types
    printf("=== Data Type Sizes ===\n");
    printf("Size of char: %zu bytes\n", sizeof(char));
    printf("Size of short: %zu bytes\n", sizeof(short));
    printf("Size of int: %zu bytes\n", sizeof(int));
    printf("Size of long: %zu bytes\n", sizeof(long));
    printf("Size of long long: %zu bytes\n", sizeof(long long));
    printf("Size of float: %zu bytes\n", sizeof(float));
    printf("Size of double: %zu bytes\n", sizeof(double));
    printf("Size of long double: %zu bytes\n", sizeof(long double));
    printf("\n");
    
    // Exercise 2: Type conversions
    printf("=== Type Conversions ===\n");
    int a = 65;
    char c = (char)a;
    printf("int %d cast to char: %c\n", a, c);
    
    float f = 3.14;
    int i = (int)f;
    printf("float %.2f cast to int: %d\n", f, i);
    
    int x = 10, y = 3;
    float result = (float)x / y;
    printf("Integer division: %d / %d = %d\n", x, y, x/y);
    printf("Float division: %d / %d = %.2f\n", x, y, result);
    printf("\n");
    
    // Exercise 3: Operator precedence
    printf("=== Operator Precedence ===\n");
    int p = 2, q = 3, r = 4;
    int res1 = p + q * r;
    int res2 = (p + q) * r;
    printf("%d + %d * %d = %d (multiplication first)\n", p, q, r, res1);
    printf("(%d + %d) * %d = %d (parentheses first)\n", p, q, r, res2);
    printf("\n");
    
    // Exercise 4: Modulo operations
    printf("=== Modulo Operations ===\n");
    int number;
    printf("Enter a number: ");
    scanf("%d", &number);
    
    // Check even/odd
    if (number % 2 == 0) {
        printf("%d is even\n", number);
    } else {
        printf("%d is odd\n", number);
    }
    
    // Last digit
    printf("Last digit: %d\n", number % 10);
    
    // Convert seconds to hours, minutes, seconds
    int seconds;
    printf("\nEnter seconds to convert: ");
    scanf("%d", &seconds);
    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;
    printf("%d seconds = %d hours, %d minutes, %d seconds\n", 
           seconds, hours, minutes, secs);
    
    return 0;
}
