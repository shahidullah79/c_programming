# Week 3: Pointers Foundation

## Learning Objectives
- Master pointer basics: declaration, initialization, dereferencing
- Understand pointer arithmetic and array-pointer relationship
- Learn pointers to pointers and const pointers
- Debug pointer-related issues
- Build confidence with pointer operations

## Daily Schedule

### Day 1-2: Pointer Basics
- What are pointers?
- Address-of operator (&)
- Dereferencing operator (*)
- Pointer declaration and initialization
- NULL pointer
- Exercise: Basic pointer operations

### Day 3-4: Pointer Arithmetic & Arrays
- Pointer arithmetic (increment, decrement, addition, subtraction)
- Arrays and pointers relationship
- Array indexing vs pointer arithmetic
- Passing arrays to functions
- Exercise: Array manipulation with pointers

### Day 5-6: Advanced Pointers
- Pointers to pointers (double pointers)
- const pointers and pointers to const
- Function pointers (introduction)
- Exercise: Complex pointer operations

### Day 7: Pointer Exercises and Debugging
- Comprehensive pointer exercises
- Common pointer mistakes
- Debugging pointer issues with GDB
- Memory visualization

## Weekly Goal
Master pointer concepts with 10+ exercises covering all aspects of pointers.

## Key Concepts
- Pointers store memory addresses
- *ptr dereferences (accesses value at address)
- &var gets the address of a variable
- Pointer arithmetic is scaled by data type size
- Arrays decay to pointers when passed to functions
- NULL is a safe pointer value (points to nothing)

## Common Pitfalls
- Dereferencing NULL or uninitialized pointers
- Pointer arithmetic on non-array pointers
- Forgetting that arrays decay to pointers
- Confusing *ptr (value) with ptr (address)

## Compilation Instructions
```bash
gcc -Wall -Wextra -g -o program_name program_name.c
./program_name
```

## Debugging Tips
- Use GDB to inspect pointer values
- Print addresses with %p format specifier
- Always initialize pointers
- Check for NULL before dereferencing
