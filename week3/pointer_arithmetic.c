/*
 * Week 3 Exercise 2: Pointer Arithmetic
 * Demonstrates: Pointer arithmetic, arrays and pointers
 */

#include <stdio.h>

void demonstrate_pointer_arithmetic() {
    int arr[] = {10, 20, 30, 40, 50};
    int *ptr = arr;  // Points to first element
    int size = sizeof(arr) / sizeof(arr[0]);
    
    printf("=== Pointer Arithmetic ===\n\n");
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    
    printf("1. Initial state:\n");
    printf("   ptr points to: arr[0] = %d\n", *ptr);
    printf("   Address: %p\n\n", (void*)ptr);
    
    // Increment
    ptr++;
    printf("2. After ptr++:\n");
    printf("   ptr now points to: arr[1] = %d\n", *ptr);
    printf("   Address: %p (increased by %zu bytes)\n", 
           (void*)ptr, sizeof(int));
    printf("\n");
    
    // Decrement
    ptr--;
    printf("3. After ptr--:\n");
    printf("   ptr back to: arr[0] = %d\n", *ptr);
    printf("\n");
    
    // Addition
    ptr = arr;  // Reset
    printf("4. Pointer addition:\n");
    printf("   ptr + 2 points to: arr[2] = %d\n", *(ptr + 2));
    printf("   Note: ptr itself hasn't changed: %p\n", (void*)ptr);
    printf("\n");
    
    // Subtraction
    printf("5. Pointer subtraction:\n");
    int *ptr2 = &arr[3];
    printf("   ptr2 points to arr[3] = %d\n", *ptr2);
    printf("   ptr2 - ptr = %ld (number of elements between them)\n", 
           ptr2 - ptr);
    printf("\n");
    
    // Array indexing vs pointer arithmetic
    printf("6. Array indexing vs pointer arithmetic:\n");
    printf("   arr[2] = %d\n", arr[2]);
    printf("   *(arr + 2) = %d (same thing!)\n", *(arr + 2));
    printf("   *(ptr + 2) = %d (same thing!)\n", *(ptr + 2));
    printf("\n");
    
    // Iterating with pointers
    printf("7. Iterating array with pointer:\n");
    printf("   ");
    for (ptr = arr; ptr < arr + size; ptr++) {
        printf("%d ", *ptr);
    }
    printf("\n");
}

void demonstrate_array_pointer_relationship() {
    int arr[5] = {1, 2, 3, 4, 5};
    
    printf("\n=== Array-Pointer Relationship ===\n\n");
    
    printf("1. Array name is a pointer to first element:\n");
    printf("   arr = %p\n", (void*)arr);
    printf("   &arr[0] = %p (same!)\n", (void*)&arr[0]);
    printf("\n");
    
    printf("2. Array indexing:\n");
    printf("   arr[0] = %d\n", arr[0]);
    printf("   *arr = %d (same!)\n", *arr);
    printf("   arr[2] = %d\n", arr[2]);
    printf("   *(arr + 2) = %d (same!)\n", *(arr + 2));
    printf("\n");
    
    printf("3. Address arithmetic:\n");
    printf("   arr + 1 = %p (next element)\n", (void*)(arr + 1));
    printf("   &arr[1] = %p (same!)\n", (void*)&arr[1]);
    printf("\n");
    
    printf("4. Size difference:\n");
    printf("   sizeof(arr) = %zu bytes (entire array)\n", sizeof(arr));
    printf("   sizeof(arr[0]) = %zu bytes (one element)\n", sizeof(arr[0]));
    printf("   sizeof(ptr) = %zu bytes (pointer size)\n", sizeof(int*));
}

int main() {
    demonstrate_pointer_arithmetic();
    demonstrate_array_pointer_relationship();
    return 0;
}
