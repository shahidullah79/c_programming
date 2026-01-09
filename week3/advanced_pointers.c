/*
 * Week 3 Exercise 4: Advanced Pointers
 * Demonstrates: Pointers to pointers, const pointers, function pointers
 */

#include <stdio.h>

void demonstrate_double_pointers() {
    int value = 42;
    int *ptr = &value;      // Pointer to int
    int **pptr = &ptr;      // Pointer to pointer to int
    
    printf("=== Pointers to Pointers ===\n\n");
    
    printf("value = %d\n", value);
    printf("Address of value: %p\n", (void*)&value);
    printf("\n");
    
    printf("ptr = &value\n");
    printf("Value of ptr: %p (address of value)\n", (void*)ptr);
    printf("*ptr = %d (value at that address)\n", *ptr);
    printf("Address of ptr: %p\n", (void*)&ptr);
    printf("\n");
    
    printf("pptr = &ptr\n");
    printf("Value of pptr: %p (address of ptr)\n", (void*)pptr);
    printf("*pptr = %p (value at that address = address of value)\n", (void*)*pptr);
    printf("**pptr = %d (value at address stored in *pptr)\n", **pptr);
    printf("\n");
    
    // Modifying through double pointer
    **pptr = 100;
    printf("After **pptr = 100:\n");
    printf("value = %d\n", value);
    printf("*ptr = %d\n", *ptr);
    printf("**pptr = %d\n", **pptr);
}

void demonstrate_const_pointers() {
    int a = 10, b = 20;
    
    printf("\n=== Const Pointers ===\n\n");
    
    // Pointer to const (cannot modify value through pointer)
    const int *ptr1 = &a;
    printf("1. const int *ptr1 (pointer to const):\n");
    printf("   *ptr1 = %d\n", *ptr1);
    printf("   Can read: Yes\n");
    printf("   Can modify *ptr1: No (compiler error)\n");
    printf("   Can change ptr1: Yes\n");
    ptr1 = &b;  // OK
    printf("   After ptr1 = &b: *ptr1 = %d\n", *ptr1);
    printf("\n");
    
    // Const pointer (cannot change what it points to)
    int *const ptr2 = &a;
    printf("2. int *const ptr2 (const pointer):\n");
    printf("   *ptr2 = %d\n", *ptr2);
    printf("   Can read: Yes\n");
    printf("   Can modify *ptr2: Yes\n");
    printf("   Can change ptr2: No (compiler error)\n");
    *ptr2 = 30;  // OK
    printf("   After *ptr2 = 30: *ptr2 = %d\n", *ptr2);
    printf("\n");
    
    // Const pointer to const (cannot modify value or pointer)
    const int *const ptr3 = &a;
    printf("3. const int *const ptr3 (const pointer to const):\n");
    printf("   *ptr3 = %d\n", *ptr3);
    printf("   Can read: Yes\n");
    printf("   Can modify *ptr3: No\n");
    printf("   Can change ptr3: No\n");
}

// Function pointer example
int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

void demonstrate_function_pointers() {
    printf("\n=== Function Pointers ===\n\n");
    
    // Function pointer declaration
    int (*func_ptr)(int, int);
    
    printf("1. Function pointer to add:\n");
    func_ptr = add;
    printf("   func_ptr = add\n");
    printf("   (*func_ptr)(5, 3) = %d\n", (*func_ptr)(5, 3));
    printf("   func_ptr(5, 3) = %d (shorthand)\n", func_ptr(5, 3));
    printf("\n");
    
    printf("2. Function pointer to multiply:\n");
    func_ptr = multiply;
    printf("   func_ptr = multiply\n");
    printf("   func_ptr(5, 3) = %d\n", func_ptr(5, 3));
    printf("\n");
    
    // Array of function pointers
    int (*operations[])(int, int) = {add, multiply};
    printf("3. Array of function pointers:\n");
    printf("   operations[0](5, 3) = %d (add)\n", operations[0](5, 3));
    printf("   operations[1](5, 3) = %d (multiply)\n", operations[1](5, 3));
}

int main() {
    demonstrate_double_pointers();
    demonstrate_const_pointers();
    demonstrate_function_pointers();
    return 0;
}
