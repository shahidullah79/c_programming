/*
 * Week 7: Stacks, Queues, and Trees Implementation
 */

#include <stdio.h>
#include <stdlib.h>

// ========== STACK ==========
typedef struct StackNode {
    int data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

Stack* stack_create(void) {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    s->size = 0;
    return s;
}

void stack_push(Stack *s, int data) {
    StackNode *node = (StackNode*)malloc(sizeof(StackNode));
    node->data = data;
    node->next = s->top;
    s->top = node;
    s->size++;
}

int stack_pop(Stack *s) {
    if (s->top == NULL) return -1;
    StackNode *temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    s->size--;
    return data;
}

int stack_peek(Stack *s) {
    return (s->top == NULL) ? -1 : s->top->data;
}

int stack_is_empty(Stack *s) {
    return s->top == NULL;
}

void stack_destroy(Stack *s) {
    while (!stack_is_empty(s)) {
        stack_pop(s);
    }
    free(s);
}

// ========== QUEUE ==========
typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

Queue* queue_create(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

void queue_enqueue(Queue *q, int data) {
    QueueNode *node = (QueueNode*)malloc(sizeof(QueueNode));
    node->data = data;
    node->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
    q->size++;
}

int queue_dequeue(Queue *q) {
    if (q->front == NULL) return -1;
    
    QueueNode *temp = q->front;
    int data = temp->data;
    q->front = q->front->next;
    
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    q->size--;
    return data;
}

int queue_peek(Queue *q) {
    return (q->front == NULL) ? -1 : q->front->data;
}

int queue_is_empty(Queue *q) {
    return q->front == NULL;
}

void queue_destroy(Queue *q) {
    while (!queue_is_empty(q)) {
        queue_dequeue(q);
    }
    free(q);
}

// ========== BINARY TREE ==========
typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode* tree_create_node(int data) {
    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

void tree_insert(TreeNode **root, int data) {
    if (*root == NULL) {
        *root = tree_create_node(data);
        return;
    }
    
    if (data < (*root)->data) {
        tree_insert(&((*root)->left), data);
    } else {
        tree_insert(&((*root)->right), data);
    }
}

void tree_inorder(TreeNode *root) {
    if (root != NULL) {
        tree_inorder(root->left);
        printf("%d ", root->data);
        tree_inorder(root->right);
    }
}

void tree_preorder(TreeNode *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        tree_preorder(root->left);
        tree_preorder(root->right);
    }
}

void tree_postorder(TreeNode *root) {
    if (root != NULL) {
        tree_postorder(root->left);
        tree_postorder(root->right);
        printf("%d ", root->data);
    }
}

TreeNode* tree_search(TreeNode *root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }
    
    if (data < root->data) {
        return tree_search(root->left, data);
    }
    return tree_search(root->right, data);
}

void tree_destroy(TreeNode *root) {
    if (root != NULL) {
        tree_destroy(root->left);
        tree_destroy(root->right);
        free(root);
    }
}

int main() {
    printf("=== Stacks, Queues, and Trees Demo ===\n\n");
    
    // Stack demo
    printf("1. STACK OPERATIONS:\n");
    Stack *s = stack_create();
    stack_push(s, 10);
    stack_push(s, 20);
    stack_push(s, 30);
    printf("   Pushed: 10, 20, 30\n");
    printf("   Peek: %d\n", stack_peek(s));
    printf("   Pop: %d\n", stack_pop(s));
    printf("   Pop: %d\n", stack_pop(s));
    printf("   Pop: %d\n", stack_pop(s));
    stack_destroy(s);
    printf("\n");
    
    // Queue demo
    printf("2. QUEUE OPERATIONS:\n");
    Queue *q = queue_create();
    queue_enqueue(q, 10);
    queue_enqueue(q, 20);
    queue_enqueue(q, 30);
    printf("   Enqueued: 10, 20, 30\n");
    printf("   Peek: %d\n", queue_peek(q));
    printf("   Dequeue: %d\n", queue_dequeue(q));
    printf("   Dequeue: %d\n", queue_dequeue(q));
    printf("   Dequeue: %d\n", queue_dequeue(q));
    queue_destroy(q);
    printf("\n");
    
    // Tree demo
    printf("3. BINARY TREE OPERATIONS:\n");
    TreeNode *root = NULL;
    tree_insert(&root, 50);
    tree_insert(&root, 30);
    tree_insert(&root, 70);
    tree_insert(&root, 20);
    tree_insert(&root, 40);
    tree_insert(&root, 60);
    tree_insert(&root, 80);
    
    printf("   Inserted: 50, 30, 70, 20, 40, 60, 80\n");
    printf("   Inorder:   ");
    tree_inorder(root);
    printf("\n");
    printf("   Preorder:  ");
    tree_preorder(root);
    printf("\n");
    printf("   Postorder: ");
    tree_postorder(root);
    printf("\n");
    
    TreeNode *found = tree_search(root, 40);
    printf("   Search 40: %s\n", found ? "Found" : "Not found");
    
    tree_destroy(root);
    
    return 0;
}
