/*
 * Week 4 Project: Linked List with Dynamic Memory
 * Demonstrates: Dynamic memory for linked list nodes
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Create a new node
Node* create_node(int data) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    
    if (new_node == NULL) {
        return NULL;
    }
    
    new_node->data = data;
    new_node->next = NULL;
    
    return new_node;
}

// Insert at beginning
Node* insert_at_head(Node *head, int data) {
    Node *new_node = create_node(data);
    
    if (new_node == NULL) {
        return head;  // Allocation failed
    }
    
    new_node->next = head;
    return new_node;
}

// Insert at end
Node* insert_at_tail(Node *head, int data) {
    Node *new_node = create_node(data);
    
    if (new_node == NULL) {
        return head;  // Allocation failed
    }
    
    if (head == NULL) {
        return new_node;
    }
    
    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    current->next = new_node;
    return head;
}

// Delete node with given data
Node* delete_node(Node *head, int data) {
    if (head == NULL) {
        return NULL;
    }
    
    // If head node contains data
    if (head->data == data) {
        Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    
    // Find node to delete
    Node *current = head;
    while (current->next != NULL && current->next->data != data) {
        current = current->next;
    }
    
    if (current->next != NULL) {
        Node *temp = current->next;
        current->next = temp->next;
        free(temp);
    }
    
    return head;
}

// Print list
void print_list(Node *head) {
    Node *current = head;
    
    printf("List: ");
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// Free entire list
void free_list(Node *head) {
    Node *current = head;
    
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    printf("=== Linked List with Dynamic Memory ===\n\n");
    
    Node *head = NULL;
    
    // Insert at head
    printf("1. Inserting at head:\n");
    head = insert_at_head(head, 10);
    head = insert_at_head(head, 20);
    head = insert_at_head(head, 30);
    print_list(head);
    printf("\n");
    
    // Insert at tail
    printf("2. Inserting at tail:\n");
    head = insert_at_tail(head, 40);
    head = insert_at_tail(head, 50);
    print_list(head);
    printf("\n");
    
    // Delete node
    printf("3. Deleting node with data 20:\n");
    head = delete_node(head, 20);
    print_list(head);
    printf("\n");
    
    // Free entire list
    printf("4. Freeing entire list:\n");
    free_list(head);
    head = NULL;
    printf("List freed. head = NULL\n");
    printf("\n");
    
    printf("=== Memory Management Complete ===\n");
    printf("All nodes properly freed. Run with Valgrind to verify:\n");
    printf("  valgrind --leak-check=full ./linked_list\n");
    
    return 0;
}
