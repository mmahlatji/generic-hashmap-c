#ifndef HASHMAP_H
#define HASHMAP_H
#include <stdbool.h>
#include <stddef.h>

#define HM_INITIAL_CAPACITY (size_t)257
#define LOAD_FACTOR_LIMIT 0.45f

typedef size_t (*HashFunction)(const void *key);              // how do we hash the keys
typedef bool (*EqualsFunction)(const void *a, const void *b); // how do we compare the keys

typedef enum
{
    HM_EMPTY,
    HM_OCCUPIED,
    HM_TOMBSTONE,
} HashEntryState;

typedef struct
{
    void *key;
    void *value;
    HashEntryState state;
} HashEntry;

typedef struct
{
    HashEntry *entries;

    size_t count;
    size_t tombstones;
    size_t capacity;
    float load_factor;

    size_t key_size;
    size_t value_size;

    HashFunction hash;
    EqualsFunction equals;

} HashMap;

HashMap *hashmap_create(const size_t key_size, const size_t value_size, EqualsFunction equals_fn, HashFunction hash_fn);

bool hashmap_put(HashMap *map, const void *key, const void *value);

HashEntry *hashmap_get(HashMap *map, const void *key);

HashEntry *hashmap_remove(HashMap *map, const void *key);

void hashmap_free(HashMap *map);

#endif
