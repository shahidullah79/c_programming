/*
 * Week 6: Test program for linked list library
 */

#include <stdio.h>
#include "linked_list_library.h"

int main() {
    printf("=== Linked List Library Test ===\n\n");
    
    // Create list
    LinkedList *list = ll_create();
    
    // Insert operations
    printf("1. Inserting elements:\n");
    ll_insert_at_head(list, 10);
    ll_insert_at_head(list, 20);
    ll_insert_at_tail(list, 30);
    ll_insert_at_tail(list, 40);
    ll_print(list);
    printf("\n");
    
    // Insert at index
    printf("2. Inserting at index 2:\n");
    ll_insert_at_index(list, 2, 25);
    ll_print(list);
    printf("\n");
    
    // Get and set
    printf("3. Get element at index 1: %d\n", ll_get(list, 1));
    printf("   Setting element at index 1 to 99:\n");
    ll_set(list, 1, 99);
    ll_print(list);
    printf("\n");
    
    // Find
    printf("4. Finding value 30: index %d\n", ll_find(list, 30));
    printf("\n");
    
    // Delete operations
    printf("5. Deleting at head:\n");
    ll_delete_at_head(list);
    ll_print(list);
    printf("\n");
    
    printf("6. Deleting value 30:\n");
    ll_delete_value(list, 30);
    ll_print(list);
    printf("\n");
    
    // Reverse
    printf("7. Reversing list:\n");
    ll_reverse(list);
    ll_print(list);
    printf("\n");
    
    // Sort
    printf("8. Sorting list:\n");
    ll_sort(list);
    ll_print(list);
    printf("\n");
    
    // Copy
    printf("9. Copying list:\n");
    LinkedList *copy = ll_copy(list);
    printf("Original: ");
    ll_print(list);
    printf("Copy:     ");
    ll_print(copy);
    printf("\n");
    
    // Merge
    printf("10. Merging two sorted lists:\n");
    LinkedList *list2 = ll_create();
    ll_insert_sorted(list2, 15);
    ll_insert_sorted(list2, 35);
    ll_insert_sorted(list2, 45);
    
    printf("List 1: ");
    ll_print(list);
    printf("List 2: ");
    ll_print(list2);
    
    LinkedList *merged = ll_merge(list, list2);
    printf("Merged: ");
    ll_print(merged);
    printf("\n");
    
    // Size
    printf("11. List size: %d\n", ll_size(list));
    printf("    Is empty: %s\n", ll_is_empty(list) ? "Yes" : "No");
    printf("\n");
    
    // Cleanup
    ll_destroy(list);
    ll_destroy(copy);
    ll_destroy(list2);
    ll_destroy(merged);
    
    printf("All lists destroyed. Memory freed.\n");
    
    return 0;
}
