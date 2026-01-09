/*
 * Week 6: Complete Linked List Library
 * Header file with all linked list operations
 */

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    int size;
} LinkedList;

// Create and destroy
LinkedList* ll_create(void);
void ll_destroy(LinkedList *list);

// Insertion
int ll_insert_at_head(LinkedList *list, int data);
int ll_insert_at_tail(LinkedList *list, int data);
int ll_insert_at_index(LinkedList *list, int index, int data);
int ll_insert_sorted(LinkedList *list, int data);

// Deletion
int ll_delete_at_head(LinkedList *list);
int ll_delete_at_tail(LinkedList *list);
int ll_delete_at_index(LinkedList *list, int index);
int ll_delete_value(LinkedList *list, int data);
void ll_clear(LinkedList *list);

// Access
int ll_get(LinkedList *list, int index);
int ll_set(LinkedList *list, int index, int data);
int ll_find(LinkedList *list, int data);
int ll_size(LinkedList *list);
int ll_is_empty(LinkedList *list);

// Display
void ll_print(LinkedList *list);
void ll_print_reverse(LinkedList *list);

// Advanced operations
LinkedList* ll_copy(LinkedList *list);
void ll_reverse(LinkedList *list);
void ll_sort(LinkedList *list);
LinkedList* ll_merge(LinkedList *list1, LinkedList *list2);

#endif
