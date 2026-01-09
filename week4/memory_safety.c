/*
 * Week 4 Exercise 2: Memory Safety Issues
 * Demonstrates: Memory leaks, dangling pointers, double free
 * WARNING: Some examples show BAD practices for educational purposes
 */

#include <stdio.h>
#include <stdlib.h>

// Example of memory leak
void memory_leak_example() {
    printf("=== Memory Leak Example ===\n\n");
    
    int *arr = (int*)malloc(10 * sizeof(int));
    
    if (arr == NULL) {
        return;
    }
    
    printf("1. Allocated memory\n");
    printf("2. Using the memory...\n");
    
    // BAD: Forgetting to free!
    // free(arr);  // This line is missing - MEMORY LEAK!
    
    printf("3. Function ends without freeing memory\n");
    printf("   Result: Memory leak - memory is lost forever\n");
    printf("   Fix: Always call free() before function returns\n\n");
    
    // Good practice (uncomment to fix):
    // free(arr);
    // arr = NULL;
}

// Example of dangling pointer
void dangling_pointer_example() {
    printf("=== Dangling Pointer Example ===\n\n");
    
    int *ptr = (int*)malloc(sizeof(int));
    
    if (ptr == NULL) {
        return;
    }
    
    *ptr = 42;
    printf("1. Allocated memory, *ptr = %d\n", *ptr);
    
    free(ptr);
    printf("2. Freed memory\n");
    
    // BAD: Using pointer after freeing
    // *ptr = 100;  // UNDEFINED BEHAVIOR!
    printf("3. WARNING: ptr still points to freed memory\n");
    printf("   Accessing *ptr is undefined behavior\n");
    printf("   Fix: Set ptr = NULL after freeing\n\n");
    
    // Good practice:
    ptr = NULL;
}

// Example of double free
void double_free_example() {
    printf("=== Double Free Example ===\n\n");
    
    int *ptr = (int*)malloc(sizeof(int));
    
    if (ptr == NULL) {
        return;
    }
    
    printf("1. Allocated memory\n");
    
    free(ptr);
    printf("2. First free() - OK\n");
    
    // BAD: Freeing again
    // free(ptr);  // UNDEFINED BEHAVIOR!
    printf("3. WARNING: Calling free(ptr) again is undefined behavior\n");
    printf("   Fix: Set ptr = NULL after first free()\n");
    printf("   Then free(NULL) is safe (does nothing)\n\n");
    
    // Good practice:
    ptr = NULL;
    free(ptr);  // Safe - free(NULL) does nothing
}

// Safe memory management function
int* safe_allocate(int size) {
    int *ptr = (int*)malloc(size * sizeof(int));
    
    if (ptr == NULL) {
        printf("Error: Memory allocation failed!\n");
        return NULL;
    }
    
    // Initialize to zero
    for (int i = 0; i < size; i++) {
        ptr[i] = 0;
    }
    
    return ptr;
}

void safe_free(int **ptr) {
    if (ptr != NULL && *ptr != NULL) {
        free(*ptr);
        *ptr = NULL;  // Prevent dangling pointer
    }
}

void demonstrate_safe_practices() {
    printf("\n=== Safe Memory Management ===\n\n");
    
    int *arr = safe_allocate(10);
    
    if (arr != NULL) {
        printf("1. Safely allocated memory\n");
        printf("2. Using memory...\n");
        
        for (int i = 0; i < 10; i++) {
            arr[i] = i * 2;
        }
        
        printf("3. Array contents: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
        
        safe_free(&arr);
        printf("4. Safely freed memory, pointer set to NULL\n");
        printf("   arr = %p (NULL)\n", (void*)arr);
    }
}

int main() {
    memory_leak_example();
    dangling_pointer_example();
    double_free_example();
    demonstrate_safe_practices();
    
    printf("\n=== Memory Safety Checklist ===\n");
    printf("✓ Check for NULL after allocation\n");
    printf("✓ Free all allocated memory\n");
    printf("✓ Set pointers to NULL after freeing\n");
    printf("✓ Don't use memory after freeing\n");
    printf("✓ Don't free the same pointer twice\n");
    printf("✓ Use Valgrind to verify no leaks\n");
    
    return 0;
}
