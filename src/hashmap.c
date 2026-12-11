#include <stdlib.h>
#include "hashmap.h"

static bool hashmap_resize(HashMap *map);

static inline size_t hashmap_probe(size_t index, size_t jump, size_t capacity)
{
    return (index + jump * jump) % capacity;
}

static bool is_prime(size_t n)
{
    if (n < 2)
        return false;
    if (n % 2 == 0)
        return n == 2;
    for (size_t d = 3; d * d <= n; d += 2)
        if (n % d == 0)
            return false;
    return true;
}

static size_t next_prime(size_t n)
{
    while (!is_prime(n))
        n++;
    return n;
}

static size_t hashmap_new_capacity(const HashMap *map)
{
    if (map->load_factor >= LOAD_FACTOR_LIMIT)
        return next_prime(map->capacity * (size_t)2 + 1);

    size_t half = (map->capacity - 1) / 2;
    if (half < HM_INITIAL_CAPACITY)
        return map->capacity; // never shrink below the initial size
    if ((float)map->count / (float)half >= LOAD_FACTOR_LIMIT)
        return map->capacity; // shrinking would overfill the table

    return next_prime(half + 1);
}

bool hashmap_put(HashMap *map, const void *key, const void *value)
{
    if (map == NULL)
        return false;

    if (map->load_factor >= LOAD_FACTOR_LIMIT)
        if (hashmap_resize(map) == false)
            return false;

    size_t index = map->hash(key);
    HashEntry *first_removed = NULL;

    for (size_t i = 0; i < map->capacity; i++)
    {
        HashEntry *entry =
            ((HashEntry *)(map->entries)) + hashmap_probe(index, i, map->capacity);

        if (entry->state == HM_OCCUPIED)
        {
            if (map->equals(entry->key, key))
            {
                entry->value = (void *)value;
                return true;
            }
            continue;
        }

        if (entry->state == HM_TOMBSTONE)
        {
            if (first_removed == NULL)
                // remeber a tombstone position to keep the map dense if a key is never found in the probe sequence
                first_removed = entry;
            continue;
        }

        HashEntry *target = (first_removed != NULL) ? first_removed : entry;
        target->key = (void *)key;
        target->value = (void *)value;
        target->state = HM_OCCUPIED;
        map->count += 1;
        if (first_removed != NULL)
            map->tombstones -= 1;
        map->load_factor =
            (float)(map->count + map->tombstones) / (float)map->capacity;
        return true;
    }
    return false;
}

HashMap *hashmap_create(size_t key_size, size_t value_size, EqualsFunction equals_fn, HashFunction hash_fn)
{
    // [HashMap][HashMap entries]
    HashMap *map = (HashMap *)malloc(sizeof(HashMap));
    if (!map)
        return NULL;
    map->capacity = HM_INITIAL_CAPACITY;
    map->count = 0;
    map->tombstones = 0;
    map->load_factor = 0.0f;
    map->key_size = key_size;
    map->value_size = value_size;
    map->hash = hash_fn;
    map->equals = equals_fn;

    map->entries = (HashEntry *)calloc(HM_INITIAL_CAPACITY, sizeof(HashEntry));

    if (!map->entries)
    {
        free(map);
        return NULL;
    }
    return map;
}

void hashmap_free(HashMap *map)
{
    if (map == NULL)
        return;
    free(map->entries); // free this first
    free(map);
}

HashEntry *hashmap_get(HashMap *map, const void *key)
{
    if (map == NULL || map->entries == NULL)
        return NULL;

    size_t index = map->hash(key);
    HashEntry *entry;
    for (size_t i = 0; i < map->capacity; i++)
    {
        entry = ((HashEntry *)(map->entries)) + hashmap_probe(index, i, map->capacity);

        if (entry->state == HM_OCCUPIED && map->equals(entry->key, key))
            return entry;

        if (entry->state == HM_EMPTY)
            return NULL; // empty slot: key absent
    }
    return NULL;
}

HashEntry *hashmap_remove(HashMap *map, const void *key)
{
    if (map == NULL || map->entries == NULL)
        return NULL;

    size_t index = map->hash(key);
    HashEntry *entry;
    for (size_t i = 0; i < map->capacity; i++)
    {
        entry = ((HashEntry *)(map->entries)) + hashmap_probe(index, i, map->capacity);

        if (entry->state == HM_OCCUPIED && map->equals(entry->key, key))
        {
            entry->state = HM_TOMBSTONE;
            map->count -= 1;
            map->tombstones += 1;
            map->load_factor =
                (float)(map->count + map->tombstones) / (float)map->capacity;
            if (hashmap_resize(map) == false)
                return NULL;
            return entry;
        }

        if (entry->state == HM_EMPTY)
            return NULL;
    }
    return NULL;
}

static bool hashmap_resize(HashMap *map)
{
    size_t new_capacity = hashmap_new_capacity(map);
    if (new_capacity == map->capacity)
        return true; // nothing to do

    HashEntry *entries = calloc(new_capacity, sizeof(HashEntry));
    if (entries == NULL)
        return false;

    for (size_t i = 0; i < map->capacity; i++)
    {
        HashEntry *entry = &map->entries[i];
        if (entry->state != HM_OCCUPIED)
            continue; // drops tombstones and empty slots

        size_t index = map->hash(entry->key);
        for (size_t j = 0; j < new_capacity; j++)
        {
            HashEntry *new_entry =
                entries + hashmap_probe(index, j, new_capacity);
            if (new_entry->state == HM_EMPTY)
            {
                new_entry->key = entry->key;
                new_entry->value = entry->value;
                new_entry->state = HM_OCCUPIED;
                break;
            }
        }
    }

    map->tombstones = 0;
    map->load_factor = (float)map->count / (float)new_capacity;
    HashEntry *old_entries = map->entries;
    map->entries = entries;
    map->capacity = new_capacity;
    free(old_entries);
    return true;
}
