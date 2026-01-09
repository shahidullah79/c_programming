/*
 * Week 3 Exercise 3: Pointers and Functions
 * Demonstrates: Passing pointers to functions, returning pointers
 */

#include <stdio.h>

// Function that takes a pointer (can modify original)
void modify_value(int *ptr) {
    *ptr = *ptr * 2;  // Double the value
    printf("Inside function: *ptr = %d\n", *ptr);
}

// Function that takes a value (cannot modify original)
void cannot_modify(int value) {
    value = value * 2;
    printf("Inside function: value = %d\n", value);
}

// Function that swaps two values using pointers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function that returns a pointer
int* find_max(int *arr, int size) {
    if (size <= 0) return NULL;
    
    int *max_ptr = arr;  // Points to first element
    
    for (int i = 1; i < size; i++) {
        if (arr[i] > *max_ptr) {
            max_ptr = &arr[i];
        }
    }
    
    return max_ptr;
}

// Function that takes array (actually receives pointer)
void print_array(int arr[], int size) {
    printf("Array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function using pointer notation
void print_array_ptr(int *arr, int size) {
    printf("Array elements (pointer notation): ");
    for (int i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int main() {
    int num = 10;
    
    printf("=== Pointers and Functions ===\n\n");
    
    // 1. Passing by value vs by pointer
    printf("1. Passing by value vs by pointer:\n");
    printf("   Original num = %d\n", num);
    
    cannot_modify(num);
    printf("   After cannot_modify(num): num = %d (unchanged!)\n", num);
    
    modify_value(&num);
    printf("   After modify_value(&num): num = %d (changed!)\n", num);
    printf("\n");
    
    // 2. Swapping values
    printf("2. Swapping values:\n");
    int x = 5, y = 10;
    printf("   Before swap: x = %d, y = %d\n", x, y);
    swap(&x, &y);
    printf("   After swap(&x, &y): x = %d, y = %d\n", x, y);
    printf("\n");
    
    // 3. Returning pointers
    printf("3. Returning pointers:\n");
    int arr[] = {3, 7, 2, 9, 1, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    print_array(arr, size);
    
    int *max = find_max(arr, size);
    if (max != NULL) {
        printf("   Maximum value: %d at index %ld\n", 
               *max, max - arr);
    }
    printf("\n");
    
    // 4. Array parameter (pointer)
    printf("4. Array parameters:\n");
    printf("   Arrays are passed as pointers:\n");
    print_array(arr, size);
    print_array_ptr(arr, size);
    printf("   Note: Both functions receive a pointer!\n");
    
    return 0;
}
