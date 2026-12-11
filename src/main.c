#include <stdint.h>
#include <stdio.h>
#include "hashmap.h"

static size_t int_hash(const void *key)
{
    return (size_t)(uintptr_t)key;
}

static bool int_equals(const void *a, const void *b)
{
    return a == b;
}

static void *box(int n)
{
    return (void *)(uintptr_t)n;
}

static int unbox(const void *p)
{
    return (int)(uintptr_t)p;
}

int main(void)
{
    HashMap *map = hashmap_create(sizeof(void *), sizeof(void *),
                                  int_equals, int_hash);
    if (map == NULL)
    {
        printf("failed to create map\n");
        return 1;
    }

    hashmap_put(map, box(10), box(287));
    hashmap_put(map, box(20), box(991));
    hashmap_put(map, box(30), box(1234));

    HashEntry *entry = hashmap_get(map, box(20));
    if (entry != NULL)
        printf("key=%d value=%d\n", unbox(entry->key), unbox(entry->value));

    hashmap_put(map, box(20), box(-1));
    entry = hashmap_get(map, box(20));
    if (entry != NULL)
        printf("key=%d value=%d (updated)\n",
               unbox(entry->key), unbox(entry->value));

    HashEntry *removed = hashmap_remove(map, box(30));
    if (removed != NULL)
        printf("removed key=%d value=%d\n",
               unbox(removed->key), unbox(removed->value));

    if (hashmap_get(map, box(30)) == NULL)
        printf("key=30 is gone\n");

    for (int i = 1; i <= 500; i++)
        hashmap_put(map, box(i), box(i * 2));
    printf("after inserts: count=%zu capacity=%zu\n",
           map->count, map->capacity);

    hashmap_free(map);
    return 0;
}
