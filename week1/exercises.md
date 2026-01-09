# Week 1 Practice Exercises

## Day 1-2 Exercises: Variables, Data Types, Operators

### Exercise 1.1: Data Type Sizes
Create a program that prints the size (in bytes) of all basic data types:
- char, short, int, long, long long
- float, double, long double
- unsigned variants

### Exercise 1.2: Type Conversions
Write a program that demonstrates:
- Implicit type conversion
- Explicit type casting
- Show what happens when you cast float to int, int to char, etc.

### Exercise 1.3: Operator Precedence
Create a program that demonstrates operator precedence:
```c
int a = 2, b = 3, c = 4;
int result = a + b * c;  // What's the result?
// Test various operator combinations
```

### Exercise 1.4: Modulo Operations
Write a program that:
- Checks if a number is even or odd
- Finds the last digit of a number
- Converts seconds to hours, minutes, seconds

## Day 3-4 Exercises: Control Flow

### Exercise 2.1: Grade Calculator
Write a program that:
- Takes a score (0-100) as input
- Uses if/else to assign letter grades (A, B, C, D, F)
- Handles invalid input

### Exercise 2.2: Prime Number Checker
Create a program that:
- Takes a number as input
- Uses a loop to check if it's prime
- Prints all prime numbers up to a given limit

### Exercise 2.3: Pattern Printing
Write programs using nested loops to print:
```
*
**
***
****
*****
```

And:
```
    *
   ***
  *****
 *******
*********
```

### Exercise 2.4: Menu-Driven Program
Create a program with a menu using switch statement:
- Option 1: Add two numbers
- Option 2: Subtract two numbers
- Option 3: Multiply two numbers
- Option 4: Divide two numbers
- Option 5: Exit

## Day 5-6 Exercises: Functions and Recursion

### Exercise 3.1: Function Basics
Write separate functions for:
- Finding maximum of two numbers
- Finding minimum of three numbers
- Checking if a number is positive, negative, or zero
- Calculating power (base^exponent)

### Exercise 3.2: Scope Practice
Create a program that demonstrates:
- Global variables
- Local variables
- Variable shadowing
- Static variables

### Exercise 3.3: Recursive Functions
Implement recursively:
- Fibonacci sequence (fib(n))
- Sum of digits (sum_digits(n))
- Greatest Common Divisor (GCD)
- Reverse a number

### Exercise 3.4: Function Overloading Simulation
Since C doesn't support overloading, create functions with different names:
- `add_int(int a, int b)`
- `add_float(float a, float b)`
- `add_double(double a, double b)`

## Day 7: Review Exercises

### Review Exercise 1: Complete Calculator
Enhance the calculator to:
- Support multiple operations in sequence
- Keep a running total
- Handle errors gracefully
- Use functions for each operation

### Review Exercise 2: Number System Converter
Create a program that converts:
- Decimal to binary
- Binary to decimal
- Decimal to hexadecimal
Use functions for each conversion.

### Review Exercise 3: Simple Banking System
Create a program with:
- Account balance (global variable)
- Functions: deposit(), withdraw(), check_balance()
- Menu-driven interface
- Input validation

## Challenge Problems

### Challenge 1: Collatz Conjecture
Write a program that:
- Takes a number n
- If n is even, divide by 2
- If n is odd, multiply by 3 and add 1
- Repeat until n becomes 1
- Count and display the number of steps

### Challenge 2: Perfect Number Checker
A perfect number is equal to the sum of its proper divisors.
Example: 6 = 1 + 2 + 3
Write a function to check if a number is perfect.

### Challenge 3: Armstrong Number
An Armstrong number is a number that equals the sum of its digits raised to the power of the number of digits.
Example: 153 = 1³ + 5³ + 3³
Write a program to find all Armstrong numbers in a range.

## Solutions Location
Create a `solutions/` directory and implement each exercise. Compare your solutions with reference implementations.
