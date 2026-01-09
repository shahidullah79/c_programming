/*
 * Week 3 Exercise 5-10: Comprehensive Pointer Exercises
 * Complete these exercises to master pointers
 */

#include <stdio.h>
#include <string.h>

// Exercise 5: Reverse array using pointers
void reverse_array(int *arr, int size) {
    int *start = arr;
    int *end = arr + size - 1;
    
    while (start < end) {
        int temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Exercise 6: Find element in array using pointer
int* find_element(int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return &arr[i];
        }
    }
    return NULL;
}

// Exercise 7: Copy array using pointers
void copy_array(int *src, int *dest, int size) {
    for (int i = 0; i < size; i++) {
        *(dest + i) = *(src + i);
    }
}

// Exercise 8: Count characters in string using pointer
int count_chars(const char *str) {
    int count = 0;
    while (*str != '\0') {
        count++;
        str++;
    }
    return count;
}

// Exercise 9: String copy using pointers
void my_strcpy_ptr(char *dest, const char *src) {
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

// Exercise 10: Swap two pointers
void swap_pointers(int **a, int **b) {
    int *temp = *a;
    *a = *b;
    *b = temp;
}

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    printf("=== Comprehensive Pointer Exercises ===\n\n");
    
    // Exercise 5: Reverse array
    printf("Exercise 5: Reverse array\n");
    int arr1[] = {1, 2, 3, 4, 5};
    printf("Original: ");
    print_array(arr1, 5);
    reverse_array(arr1, 5);
    printf("Reversed: ");
    print_array(arr1, 5);
    printf("\n");
    
    // Exercise 6: Find element
    printf("Exercise 6: Find element\n");
    int arr2[] = {10, 20, 30, 40, 50};
    int *found = find_element(arr2, 5, 30);
    if (found != NULL) {
        printf("Found 30 at index %ld\n", found - arr2);
    }
    printf("\n");
    
    // Exercise 7: Copy array
    printf("Exercise 7: Copy array\n");
    int src[] = {1, 2, 3, 4, 5};
    int dest[5];
    copy_array(src, dest, 5);
    printf("Source: ");
    print_array(src, 5);
    printf("Dest:   ");
    print_array(dest, 5);
    printf("\n");
    
    // Exercise 8: Count characters
    printf("Exercise 8: Count characters\n");
    const char *str = "Hello, World!";
    printf("String: '%s'\n", str);
    printf("Length: %d\n", count_chars(str));
    printf("\n");
    
    // Exercise 9: String copy
    printf("Exercise 9: String copy\n");
    char dest_str[100];
    const char *src_str = "Pointer exercise";
    my_strcpy_ptr(dest_str, src_str);
    printf("Source: '%s'\n", src_str);
    printf("Dest:   '%s'\n", dest_str);
    printf("\n");
    
    // Exercise 10: Swap pointers
    printf("Exercise 10: Swap pointers\n");
    int x = 10, y = 20;
    int *ptr1 = &x, *ptr2 = &y;
    printf("Before swap:\n");
    printf("  ptr1 points to: %d\n", *ptr1);
    printf("  ptr2 points to: %d\n", *ptr2);
    swap_pointers(&ptr1, &ptr2);
    printf("After swap:\n");
    printf("  ptr1 points to: %d\n", *ptr1);
    printf("  ptr2 points to: %d\n", *ptr2);
    
    return 0;
}
