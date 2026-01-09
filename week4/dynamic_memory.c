/*
 * Week 4 Exercise 1: Dynamic Memory Allocation Basics
 * Demonstrates: malloc, calloc, realloc, free
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void demonstrate_malloc() {
    printf("=== malloc() - Allocate Memory ===\n\n");
    
    // Allocate memory for 10 integers
    int *arr = (int*)malloc(10 * sizeof(int));
    
    if (arr == NULL) {
        printf("Error: Memory allocation failed!\n");
        return;
    }
    
    printf("1. Allocated memory for 10 integers\n");
    printf("   Size: %zu bytes\n", 10 * sizeof(int));
    printf("   Note: Memory is NOT initialized (contains garbage)\n\n");
    
    // Initialize manually
    for (int i = 0; i < 10; i++) {
        arr[i] = i * i;
    }
    
    printf("2. Initialized array:\n");
    printf("   ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    
    // Free the memory
    free(arr);
    printf("3. Memory freed with free(arr)\n");
    printf("   Note: arr still points to freed memory (dangling pointer!)\n");
    printf("   Best practice: Set to NULL after freeing\n");
    arr = NULL;  // Good practice
}

void demonstrate_calloc() {
    printf("\n=== calloc() - Allocate and Zero-Initialize ===\n\n");
    
    // Allocate and zero-initialize memory for 10 integers
    int *arr = (int*)calloc(10, sizeof(int));
    
    if (arr == NULL) {
        printf("Error: Memory allocation failed!\n");
        return;
    }
    
    printf("1. Allocated memory for 10 integers using calloc()\n");
    printf("   Size: %zu bytes\n", 10 * sizeof(int));
    printf("   Note: Memory IS initialized to zero\n\n");
    
    printf("2. Array contents (all zeros):\n");
    printf("   ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    
    free(arr);
    arr = NULL;
}

void demonstrate_realloc() {
    printf("\n=== realloc() - Resize Memory ===\n\n");
    
    // Initially allocate for 5 integers
    int *arr = (int*)malloc(5 * sizeof(int));
    
    if (arr == NULL) {
        printf("Error: Memory allocation failed!\n");
        return;
    }
    
    printf("1. Initially allocated for 5 integers:\n");
    for (int i = 0; i < 5; i++) {
        arr[i] = i;
    }
    printf("   ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    
    // Resize to 10 integers
    int *new_arr = (int*)realloc(arr, 10 * sizeof(int));
    
    if (new_arr == NULL) {
        printf("Error: Reallocation failed!\n");
        free(arr);
        return;
    }
    
    arr = new_arr;  // Use new pointer (may be same or different)
    
    printf("2. Resized to 10 integers:\n");
    printf("   Original data preserved:\n");
    printf("   ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    // Initialize new elements
    for (int i = 5; i < 10; i++) {
        arr[i] = i;
    }
    
    printf("   After adding new elements:\n");
    printf("   ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    
    free(arr);
    arr = NULL;
}

void demonstrate_dynamic_string() {
    printf("\n=== Dynamic String Allocation ===\n\n");
    
    // Allocate memory for a string
    char *str = (char*)malloc(100 * sizeof(char));
    
    if (str == NULL) {
        printf("Error: Memory allocation failed!\n");
        return;
    }
    
    strcpy(str, "Hello, Dynamic Memory!");
    printf("1. Dynamic string: '%s'\n", str);
    printf("   Length: %zu\n", strlen(str));
    printf("\n");
    
    // Resize if needed
    if (strlen(str) + 20 > 100) {
        str = (char*)realloc(str, (strlen(str) + 20) * sizeof(char));
        if (str == NULL) {
            printf("Error: Reallocation failed!\n");
            return;
        }
    }
    
    strcat(str, " Extended!");
    printf("2. After extension: '%s'\n", str);
    printf("\n");
    
    free(str);
    str = NULL;
}

int main() {
    demonstrate_malloc();
    demonstrate_calloc();
    demonstrate_realloc();
    demonstrate_dynamic_string();
    
    printf("\n=== Memory Management Best Practices ===\n");
    printf("1. Always check for NULL after allocation\n");
    printf("2. Always free() what you malloc()\n");
    printf("3. Set pointer to NULL after freeing\n");
    printf("4. Use Valgrind to check for leaks\n");
    
    return 0;
}
