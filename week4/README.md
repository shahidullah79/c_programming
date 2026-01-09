# Week 4: Memory Management

## Learning Objectives
- Master dynamic memory allocation (malloc, calloc, realloc, free)
- Understand memory leaks and how to prevent them
- Learn to use Valgrind for memory debugging
- Build dynamic data structures
- Implement resizable buffers

## Daily Schedule

### Day 1-2: Dynamic Memory Allocation
- malloc() - allocate memory
- calloc() - allocate and zero-initialize
- realloc() - resize allocated memory
- free() - deallocate memory
- Exercise: Dynamic arrays

### Day 3-4: Memory Safety
- Memory leaks - what they are and how to prevent
- Dangling pointers - accessing freed memory
- Double free errors
- Using Valgrind to detect memory issues
- Exercise: Debug memory problems

### Day 5-6: Dynamic Data Structures
- Dynamic arrays with automatic resizing
- Building a simple dynamic string buffer
- Exercise: Implement resizable containers

### Day 7: Memory Management Project
- Build a complete dynamic data structure
- Implement proper memory management
- Test with Valgrind

## Weekly Goal
Build a dynamic data structure (linked list or dynamic array) with proper memory management.

## Key Concepts
- malloc(size) allocates uninitialized memory
- calloc(count, size) allocates zero-initialized memory
- realloc(ptr, new_size) resizes existing allocation
- Always free() what you malloc()
- Check for NULL after allocation
- Use Valgrind to find memory leaks

## Common Pitfalls
- Forgetting to free allocated memory
- Using memory after freeing it
- Freeing the same pointer twice
- Not checking for allocation failure
- Memory leaks in loops

## Compilation Instructions
```bash
gcc -Wall -Wextra -g -o program_name program_name.c
./program_name

# Check for memory leaks
valgrind --leak-check=full ./program_name
```

## Valgrind Usage
```bash
valgrind --leak-check=full --show-leak-kinds=all ./program_name
```
