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

static void stats(const HashMap *map, const char *label)
{
    printf("%-28s count=%5zu  tombstones=%5zu  capacity=%6zu  "
           "load_factor=%.3f\n",
           label, map->count, map->tombstones, map->capacity,
           map->load_factor);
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

    for (int i = 1; i <= 5000; i++)
        hashmap_put(map, box(i), box(i));
    stats(map, "5000 inserts");

    /* Deletes turn slots into tombstones; live count drops but the
       physical fill (count + tombstones) stays high. */
    for (int i = 2; i <= 5000; i += 2)
        hashmap_remove(map, box(i));
    stats(map, "remove evens");

    /* Reinserting pushes the physical fill over the limit, forcing a
       resize that compacts the tombstones away. */
    for (int i = 2; i <= 5000; i += 2)
        hashmap_put(map, box(i), box(i));
    stats(map, "reinsert evens");

    /* Removing again triggers the shrink path. */
    for (int i = 1; i <= 5000; i++)
        hashmap_remove(map, box(i));
    stats(map, "remove everything");

    hashmap_free(map);
    return 0;
}
