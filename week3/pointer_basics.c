/*
 * Week 3 Exercise 1: Pointer Basics
 * Demonstrates: Declaration, initialization, address-of, dereferencing
 */

#include <stdio.h>

int main() {
    int num = 42;
    int *ptr;  // Pointer declaration
    
    printf("=== Pointer Basics ===\n\n");
    
    // Address-of operator
    printf("1. Address-of operator (&):\n");
    printf("   Value of num: %d\n", num);
    printf("   Address of num: %p\n", (void*)&num);
    printf("\n");
    
    // Pointer initialization
    ptr = &num;  // ptr now points to num
    printf("2. Pointer initialization:\n");
    printf("   ptr = &num\n");
    printf("   Value of ptr (address it stores): %p\n", (void*)ptr);
    printf("   Address of ptr itself: %p\n", (void*)&ptr);
    printf("\n");
    
    // Dereferencing
    printf("3. Dereferencing operator (*):\n");
    printf("   Value at address stored in ptr: %d\n", *ptr);
    printf("   *ptr is the same as num: %s\n", (*ptr == num) ? "Yes" : "No");
    printf("\n");
    
    // Modifying through pointer
    printf("4. Modifying value through pointer:\n");
    printf("   Before: num = %d\n", num);
    *ptr = 100;  // Modify num through pointer
    printf("   *ptr = 100\n");
    printf("   After: num = %d\n", num);
    printf("\n");
    
    // NULL pointer
    printf("5. NULL pointer:\n");
    int *null_ptr = NULL;
    printf("   null_ptr = NULL\n");
    printf("   Value of null_ptr: %p\n", (void*)null_ptr);
    if (null_ptr == NULL) {
        printf("   null_ptr is NULL (safe to check, unsafe to dereference)\n");
    }
    printf("\n");
    
    // Uninitialized pointer (dangerous!)
    printf("6. Uninitialized pointer (WARNING - undefined behavior):\n");
    int *uninit_ptr;
    printf("   int *uninit_ptr; (not initialized)\n");
    printf("   Value of uninit_ptr: %p (garbage address)\n", (void*)uninit_ptr);
    printf("   WARNING: Never dereference uninitialized pointers!\n");
    
    return 0;
}
