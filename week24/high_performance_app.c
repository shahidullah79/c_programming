/*
 * Month 6 Capstone: High-Performance Application
 * Demonstrates: Optimization, profiling, memory pools, cache awareness
 * 
 * This is a high-performance key-value store with:
 * - Memory pool allocator
 * - Cache-friendly data structures
 * - Optimized hash function
 * - Lock-free operations (single-threaded)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define POOL_SIZE (1024 * 1024)  // 1MB memory pool
#define HASH_TABLE_SIZE 1024
#define MAX_KEY_LENGTH 64

// Memory pool allocator
typedef struct {
    char *pool;
    size_t size;
    size_t used;
} MemoryPool;

MemoryPool* pool_create(size_t size) {
    MemoryPool *mp = (MemoryPool*)malloc(sizeof(MemoryPool));
    mp->pool = (char*)aligned_alloc(64, size);  // Cache line aligned
    mp->size = size;
    mp->used = 0;
    return mp;
}

void* pool_alloc(MemoryPool *mp, size_t size) {
    // Align to 8 bytes
    size = (size + 7) & ~7;
    
    if (mp->used + size > mp->size) {
        return NULL;  // Pool exhausted
    }
    
    void *ptr = mp->pool + mp->used;
    mp->used += size;
    return ptr;
}

void pool_destroy(MemoryPool *mp) {
    if (mp) {
        free(mp->pool);
        free(mp);
    }
}

// Optimized hash function (FNV-1a)
static inline uint32_t hash_key(const char *key) {
    uint32_t hash = 2166136261u;
    while (*key) {
        hash ^= (uint8_t)*key;
        hash *= 16777619u;
        key++;
    }
    return hash % HASH_TABLE_SIZE;
}

// Key-value pair (cache-friendly layout)
typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
    uint32_t hash;  // Cached hash for faster lookups
} KVPair;

// Hash table bucket
typedef struct Bucket {
    KVPair *pairs;
    int count;
    int capacity;
} Bucket;

// High-performance key-value store
typedef struct {
    Bucket *buckets;
    MemoryPool *pool;
    int total_items;
} KVStore;

KVStore* kv_create(void) {
    KVStore *store = (KVStore*)malloc(sizeof(KVStore));
    store->pool = pool_create(POOL_SIZE);
    
    // Allocate buckets (cache-aligned)
    store->buckets = (Bucket*)aligned_alloc(64, 
                                           HASH_TABLE_SIZE * sizeof(Bucket));
    
    // Initialize buckets
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        store->buckets[i].pairs = NULL;
        store->buckets[i].count = 0;
        store->buckets[i].capacity = 0;
    }
    
    store->total_items = 0;
    return store;
}

// Insert with optimization
int kv_insert(KVStore *store, const char *key, int value) {
    uint32_t hash = hash_key(key);
    Bucket *bucket = &store->buckets[hash];
    
    // Check if key exists
    for (int i = 0; i < bucket->count; i++) {
        if (strcmp(bucket->pairs[i].key, key) == 0) {
            bucket->pairs[i].value = value;  // Update
            return 1;
        }
    }
    
    // Resize if needed
    if (bucket->count >= bucket->capacity) {
        int new_cap = (bucket->capacity == 0) ? 4 : bucket->capacity * 2;
        KVPair *new_pairs = (KVPair*)pool_alloc(store->pool, 
                                                new_cap * sizeof(KVPair));
        if (new_pairs == NULL) {
            return 0;  // Pool exhausted
        }
        
        // Copy existing pairs
        memcpy(new_pairs, bucket->pairs, 
               bucket->count * sizeof(KVPair));
        bucket->pairs = new_pairs;
        bucket->capacity = new_cap;
    }
    
    // Insert new pair
    KVPair *pair = &bucket->pairs[bucket->count];
    strncpy(pair->key, key, MAX_KEY_LENGTH - 1);
    pair->key[MAX_KEY_LENGTH - 1] = '\0';
    pair->value = value;
    pair->hash = hash;
    
    bucket->count++;
    store->total_items++;
    return 1;
}

// Fast lookup
int kv_get(KVStore *store, const char *key, int *value) {
    uint32_t hash = hash_key(key);
    Bucket *bucket = &store->buckets[hash];
    
    // Linear search in bucket (usually small)
    for (int i = 0; i < bucket->count; i++) {
        if (strcmp(bucket->pairs[i].key, key) == 0) {
            *value = bucket->pairs[i].value;
            return 1;
        }
    }
    
    return 0;  // Not found
}

// Delete key
int kv_delete(KVStore *store, const char *key) {
    uint32_t hash = hash_key(key);
    Bucket *bucket = &store->buckets[hash];
    
    for (int i = 0; i < bucket->count; i++) {
        if (strcmp(bucket->pairs[i].key, key) == 0) {
            // Move last element to this position
            bucket->pairs[i] = bucket->pairs[bucket->count - 1];
            bucket->count--;
            store->total_items--;
            return 1;
        }
    }
    
    return 0;
}

void kv_destroy(KVStore *store) {
    if (store) {
        pool_destroy(store->pool);
        free(store->buckets);
        free(store);
    }
}

// Performance test
void performance_test(void) {
    KVStore *store = kv_create();
    const int num_ops = 100000;
    
    printf("=== High-Performance KV Store Benchmark ===\n\n");
    
    // Insert performance
    clock_t start = clock();
    for (int i = 0; i < num_ops; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key%d", i);
        kv_insert(store, key, i);
    }
    clock_t end = clock();
    double insert_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Insert %d items: %.4f seconds (%.0f ops/sec)\n",
           num_ops, insert_time, num_ops / insert_time);
    
    // Lookup performance
    start = clock();
    int value;
    int found = 0;
    for (int i = 0; i < num_ops; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key%d", i);
        if (kv_get(store, key, &value)) {
            found++;
        }
    }
    end = clock();
    double lookup_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Lookup %d items: %.4f seconds (%.0f ops/sec)\n",
           num_ops, lookup_time, num_ops / lookup_time);
    printf("Found: %d/%d\n", found, num_ops);
    
    // Delete performance
    start = clock();
    int deleted = 0;
    for (int i = 0; i < num_ops; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key%d", i);
        if (kv_delete(store, key)) {
            deleted++;
        }
    }
    end = clock();
    double delete_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Delete %d items: %.4f seconds (%.0f ops/sec)\n",
           num_ops, delete_time, num_ops / delete_time);
    printf("Deleted: %d/%d\n", deleted, num_ops);
    
    printf("\nTotal items in store: %d\n", store->total_items);
    
    kv_destroy(store);
    
    printf("\n=== Optimization Features ===\n");
    printf("✓ Memory pool allocator (reduces malloc overhead)\n");
    printf("✓ Cache-aligned data structures\n");
    printf("✓ Optimized hash function (FNV-1a)\n");
    printf("✓ Cached hash values\n");
    printf("✓ Compact data layout\n");
}

int main() {
    // Basic functionality test
    KVStore *store = kv_create();
    
    printf("=== Basic Functionality Test ===\n\n");
    
    kv_insert(store, "apple", 10);
    kv_insert(store, "banana", 20);
    kv_insert(store, "cherry", 30);
    
    int value;
    if (kv_get(store, "apple", &value)) {
        printf("apple = %d\n", value);
    }
    
    if (kv_get(store, "banana", &value)) {
        printf("banana = %d\n", value);
    }
    
    kv_delete(store, "banana");
    if (!kv_get(store, "banana", &value)) {
        printf("banana deleted successfully\n");
    }
    
    kv_destroy(store);
    
    printf("\n");
    
    // Performance benchmark
    performance_test();
    
    printf("\n=== Profiling Instructions ===\n");
    printf("Compile with: gcc -O3 -pg -o app high_performance_app.c\n");
    printf("Run: ./app\n");
    printf("Profile: gprof app gmon.out > profile.txt\n");
    printf("Or use: perf record ./app && perf report\n");
    
    return 0;
}
