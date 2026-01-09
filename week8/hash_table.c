/*
 * Week 8: Hash Table with Collision Resolution
 * Implements: Chaining for collision resolution
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

typedef struct HashNode {
    char *key;
    int value;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode **buckets;
    int size;
} HashTable;

// Hash function (djb2 algorithm)
unsigned int hash(const char *key) {
    unsigned int hash = 5381;
    int c;
    
    while ((c = *key++)) {
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    }
    
    return hash % TABLE_SIZE;
}

// Create hash table
HashTable* ht_create(void) {
    HashTable *ht = (HashTable*)malloc(sizeof(HashTable));
    ht->buckets = (HashNode**)calloc(TABLE_SIZE, sizeof(HashNode*));
    ht->size = 0;
    return ht;
}

// Create hash node
HashNode* create_node(const char *key, int value) {
    HashNode *node = (HashNode*)malloc(sizeof(HashNode));
    node->key = (char*)malloc(strlen(key) + 1);
    strcpy(node->key, key);
    node->value = value;
    node->next = NULL;
    return node;
}

// Insert key-value pair
void ht_insert(HashTable *ht, const char *key, int value) {
    unsigned int index = hash(key);
    HashNode *node = ht->buckets[index];
    
    // Check if key already exists
    while (node != NULL) {
        if (strcmp(node->key, key) == 0) {
            node->value = value;  // Update existing
            return;
        }
        node = node->next;
    }
    
    // Insert at head of chain
    HashNode *new_node = create_node(key, value);
    new_node->next = ht->buckets[index];
    ht->buckets[index] = new_node;
    ht->size++;
}

// Get value by key
int ht_get(HashTable *ht, const char *key) {
    unsigned int index = hash(key);
    HashNode *node = ht->buckets[index];
    
    while (node != NULL) {
        if (strcmp(node->key, key) == 0) {
            return node->value;
        }
        node = node->next;
    }
    
    return -1;  // Not found
}

// Delete key-value pair
int ht_delete(HashTable *ht, const char *key) {
    unsigned int index = hash(key);
    HashNode *node = ht->buckets[index];
    HashNode *prev = NULL;
    
    while (node != NULL) {
        if (strcmp(node->key, key) == 0) {
            if (prev == NULL) {
                ht->buckets[index] = node->next;
            } else {
                prev->next = node->next;
            }
            
            free(node->key);
            free(node);
            ht->size--;
            return 1;  // Success
        }
        prev = node;
        node = node->next;
    }
    
    return 0;  // Not found
}

// Check if key exists
int ht_contains(HashTable *ht, const char *key) {
    return ht_get(ht, key) != -1;
}

// Print hash table
void ht_print(HashTable *ht) {
    printf("Hash Table (size: %d):\n", ht->size);
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode *node = ht->buckets[i];
        if (node != NULL) {
            printf("  [%d]: ", i);
            while (node != NULL) {
                printf("%s=%d -> ", node->key, node->value);
                node = node->next;
            }
            printf("NULL\n");
        }
    }
}

// Destroy hash table
void ht_destroy(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode *node = ht->buckets[i];
        while (node != NULL) {
            HashNode *temp = node;
            node = node->next;
            free(temp->key);
            free(temp);
        }
    }
    free(ht->buckets);
    free(ht);
}

int main() {
    printf("=== Hash Table with Chaining ===\n\n");
    
    HashTable *ht = ht_create();
    
    // Insert operations
    printf("1. Inserting key-value pairs:\n");
    ht_insert(ht, "apple", 10);
    ht_insert(ht, "banana", 20);
    ht_insert(ht, "cherry", 30);
    ht_insert(ht, "date", 40);
    ht_insert(ht, "elderberry", 50);
    ht_print(ht);
    printf("\n");
    
    // Get operations
    printf("2. Getting values:\n");
    printf("   apple: %d\n", ht_get(ht, "apple"));
    printf("   banana: %d\n", ht_get(ht, "banana"));
    printf("   cherry: %d\n", ht_get(ht, "cherry"));
    printf("\n");
    
    // Update
    printf("3. Updating 'apple' to 100:\n");
    ht_insert(ht, "apple", 100);
    printf("   apple: %d\n", ht_get(ht, "apple"));
    printf("\n");
    
    // Contains
    printf("4. Checking existence:\n");
    printf("   Contains 'date': %s\n", ht_contains(ht, "date") ? "Yes" : "No");
    printf("   Contains 'fig': %s\n", ht_contains(ht, "fig") ? "Yes" : "No");
    printf("\n");
    
    // Delete
    printf("5. Deleting 'banana':\n");
    ht_delete(ht, "banana");
    ht_print(ht);
    printf("\n");
    
    // Collision demonstration
    printf("6. Demonstrating collision handling:\n");
    printf("   Adding keys that may hash to same bucket...\n");
    ht_insert(ht, "test1", 1);
    ht_insert(ht, "test2", 2);
    ht_insert(ht, "test3", 3);
    ht_print(ht);
    printf("\n");
    
    ht_destroy(ht);
    printf("Hash table destroyed. Memory freed.\n");
    
    return 0;
}
