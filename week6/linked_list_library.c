/*
 * Week 6: Complete Linked List Library Implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include "linked_list_library.h"

// Create new linked list
LinkedList* ll_create(void) {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->size = 0;
    return list;
}

// Destroy linked list
void ll_destroy(LinkedList *list) {
    if (list == NULL) return;
    ll_clear(list);
    free(list);
}

// Create new node
static Node* create_node(int data) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    return node;
}

// Insert at head
int ll_insert_at_head(LinkedList *list, int data) {
    if (list == NULL) return 0;
    
    Node *new_node = create_node(data);
    if (new_node == NULL) return 0;
    
    new_node->next = list->head;
    list->head = new_node;
    list->size++;
    return 1;
}

// Insert at tail
int ll_insert_at_tail(LinkedList *list, int data) {
    if (list == NULL) return 0;
    
    Node *new_node = create_node(data);
    if (new_node == NULL) return 0;
    
    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    
    list->size++;
    return 1;
}

// Insert at index
int ll_insert_at_index(LinkedList *list, int index, int data) {
    if (list == NULL || index < 0 || index > list->size) {
        return 0;
    }
    
    if (index == 0) {
        return ll_insert_at_head(list, data);
    }
    
    Node *new_node = create_node(data);
    if (new_node == NULL) return 0;
    
    Node *current = list->head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;
    list->size++;
    return 1;
}

// Insert sorted (assumes list is sorted)
int ll_insert_sorted(LinkedList *list, int data) {
    if (list == NULL) return 0;
    
    if (list->head == NULL || data <= list->head->data) {
        return ll_insert_at_head(list, data);
    }
    
    Node *new_node = create_node(data);
    if (new_node == NULL) return 0;
    
    Node *current = list->head;
    while (current->next != NULL && current->next->data < data) {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;
    list->size++;
    return 1;
}

// Delete at head
int ll_delete_at_head(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        return 0;
    }
    
    Node *temp = list->head;
    list->head = list->head->next;
    free(temp);
    list->size--;
    return 1;
}

// Delete at tail
int ll_delete_at_tail(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        return 0;
    }
    
    if (list->head->next == NULL) {
        free(list->head);
        list->head = NULL;
    } else {
        Node *current = list->head;
        while (current->next->next != NULL) {
            current = current->next;
        }
        free(current->next);
        current->next = NULL;
    }
    
    list->size--;
    return 1;
}

// Delete at index
int ll_delete_at_index(LinkedList *list, int index) {
    if (list == NULL || index < 0 || index >= list->size) {
        return 0;
    }
    
    if (index == 0) {
        return ll_delete_at_head(list);
    }
    
    Node *current = list->head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    
    Node *temp = current->next;
    current->next = temp->next;
    free(temp);
    list->size--;
    return 1;
}

// Delete by value
int ll_delete_value(LinkedList *list, int data) {
    if (list == NULL || list->head == NULL) {
        return 0;
    }
    
    if (list->head->data == data) {
        return ll_delete_at_head(list);
    }
    
    Node *current = list->head;
    while (current->next != NULL && current->next->data != data) {
        current = current->next;
    }
    
    if (current->next == NULL) {
        return 0;  // Not found
    }
    
    Node *temp = current->next;
    current->next = temp->next;
    free(temp);
    list->size--;
    return 1;
}

// Clear list
void ll_clear(LinkedList *list) {
    if (list == NULL) return;
    
    while (list->head != NULL) {
        ll_delete_at_head(list);
    }
}

// Get element at index
int ll_get(LinkedList *list, int index) {
    if (list == NULL || index < 0 || index >= list->size) {
        return -1;  // Error value
    }
    
    Node *current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    
    return current->data;
}

// Set element at index
int ll_set(LinkedList *list, int index, int data) {
    if (list == NULL || index < 0 || index >= list->size) {
        return 0;
    }
    
    Node *current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    
    current->data = data;
    return 1;
}

// Find element
int ll_find(LinkedList *list, int data) {
    if (list == NULL) return -1;
    
    Node *current = list->head;
    int index = 0;
    
    while (current != NULL) {
        if (current->data == data) {
            return index;
        }
        current = current->next;
        index++;
    }
    
    return -1;  // Not found
}

// Get size
int ll_size(LinkedList *list) {
    return (list == NULL) ? 0 : list->size;
}

// Check if empty
int ll_is_empty(LinkedList *list) {
    return (list == NULL || list->head == NULL);
}

// Print list
void ll_print(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    Node *current = list->head;
    printf("List: ");
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// Print reverse (recursive helper)
static void print_reverse_helper(Node *node) {
    if (node == NULL) return;
    print_reverse_helper(node->next);
    printf("%d -> ", node->data);
}

void ll_print_reverse(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    printf("List (reverse): ");
    print_reverse_helper(list->head);
    printf("NULL\n");
}

// Copy list
LinkedList* ll_copy(LinkedList *list) {
    if (list == NULL) return NULL;
    
    LinkedList *new_list = ll_create();
    if (new_list == NULL) return NULL;
    
    Node *current = list->head;
    while (current != NULL) {
        ll_insert_at_tail(new_list, current->data);
        current = current->next;
    }
    
    return new_list;
}

// Reverse list
void ll_reverse(LinkedList *list) {
    if (list == NULL || list->head == NULL || list->head->next == NULL) {
        return;
    }
    
    Node *prev = NULL;
    Node *current = list->head;
    Node *next = NULL;
    
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    
    list->head = prev;
}

// Sort list (bubble sort - simple but not efficient)
void ll_sort(LinkedList *list) {
    if (list == NULL || list->head == NULL || list->head->next == NULL) {
        return;
    }
    
    int swapped;
    do {
        swapped = 0;
        Node *current = list->head;
        
        while (current->next != NULL) {
            if (current->data > current->next->data) {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = 1;
            }
            current = current->next;
        }
    } while (swapped);
}

// Merge two sorted lists
LinkedList* ll_merge(LinkedList *list1, LinkedList *list2) {
    if (list1 == NULL) return ll_copy(list2);
    if (list2 == NULL) return ll_copy(list1);
    
    LinkedList *merged = ll_create();
    if (merged == NULL) return NULL;
    
    Node *curr1 = list1->head;
    Node *curr2 = list2->head;
    
    while (curr1 != NULL && curr2 != NULL) {
        if (curr1->data <= curr2->data) {
            ll_insert_at_tail(merged, curr1->data);
            curr1 = curr1->next;
        } else {
            ll_insert_at_tail(merged, curr2->data);
            curr2 = curr2->next;
        }
    }
    
    while (curr1 != NULL) {
        ll_insert_at_tail(merged, curr1->data);
        curr1 = curr1->next;
    }
    
    while (curr2 != NULL) {
        ll_insert_at_tail(merged, curr2->data);
        curr2 = curr2->next;
    }
    
    return merged;
}
