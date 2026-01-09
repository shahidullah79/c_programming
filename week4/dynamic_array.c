/*
 * Week 4 Project: Dynamic Array Implementation
 * Demonstrates: Resizable array, proper memory management
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

// Create a new dynamic array
DynamicArray* da_create(int initial_capacity) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    
    if (da == NULL) {
        return NULL;
    }
    
    da->data = (int*)malloc(initial_capacity * sizeof(int));
    
    if (da->data == NULL) {
        free(da);
        return NULL;
    }
    
    da->size = 0;
    da->capacity = initial_capacity;
    
    return da;
}

// Destroy dynamic array and free memory
void da_destroy(DynamicArray *da) {
    if (da != NULL) {
        if (da->data != NULL) {
            free(da->data);
            da->data = NULL;
        }
        free(da);
    }
}

// Resize array if needed
int da_resize(DynamicArray *da) {
    if (da->size >= da->capacity) {
        int new_capacity = da->capacity * 2;
        int *new_data = (int*)realloc(da->data, new_capacity * sizeof(int));
        
        if (new_data == NULL) {
            return 0;  // Resize failed
        }
        
        da->data = new_data;
        da->capacity = new_capacity;
    }
    return 1;  // Success
}

// Append element to array
int da_append(DynamicArray *da, int value) {
    if (da == NULL) {
        return 0;
    }
    
    if (!da_resize(da)) {
        return 0;  // Resize failed
    }
    
    da->data[da->size] = value;
    da->size++;
    
    return 1;  // Success
}

// Get element at index
int da_get(DynamicArray *da, int index) {
    if (da == NULL || index < 0 || index >= da->size) {
        return -1;  // Error
    }
    
    return da->data[index];
}

// Set element at index
int da_set(DynamicArray *da, int index, int value) {
    if (da == NULL || index < 0 || index >= da->size) {
        return 0;  // Error
    }
    
    da->data[index] = value;
    return 1;  // Success
}

// Print array
void da_print(DynamicArray *da) {
    if (da == NULL) {
        printf("Array is NULL\n");
        return;
    }
    
    printf("Array (size=%d, capacity=%d): ", da->size, da->capacity);
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->data[i]);
    }
    printf("\n");
}

int main() {
    printf("=== Dynamic Array Implementation ===\n\n");
    
    // Create dynamic array
    DynamicArray *da = da_create(2);
    
    if (da == NULL) {
        printf("Error: Failed to create dynamic array\n");
        return 1;
    }
    
    printf("1. Created dynamic array with capacity 2\n");
    da_print(da);
    printf("\n");
    
    // Append elements (will trigger resize)
    printf("2. Appending elements:\n");
    for (int i = 0; i < 10; i++) {
        if (da_append(da, i * 10)) {
            printf("   Appended %d\n", i * 10);
        } else {
            printf("   Error appending %d\n", i * 10);
        }
    }
    printf("\n");
    
    da_print(da);
    printf("\n");
    
    // Access elements
    printf("3. Accessing elements:\n");
    printf("   da_get(da, 0) = %d\n", da_get(da, 0));
    printf("   da_get(da, 5) = %d\n", da_get(da, 5));
    printf("   da_get(da, 9) = %d\n", da_get(da, 9));
    printf("\n");
    
    // Modify elements
    printf("4. Modifying elements:\n");
    da_set(da, 0, 999);
    da_set(da, 5, 555);
    da_print(da);
    printf("\n");
    
    // Clean up
    printf("5. Destroying array and freeing memory\n");
    da_destroy(da);
    da = NULL;
    
    printf("\n=== Memory Management Complete ===\n");
    printf("All memory properly freed. Run with Valgrind to verify:\n");
    printf("  valgrind --leak-check=full ./dynamic_array\n");
    
    return 0;
}
