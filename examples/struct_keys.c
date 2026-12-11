#include <stdio.h>
#include "hashmap.h"

typedef struct
{
    int x;
    int y;
} Point;

static size_t point_hash(const void *key)
{
    const Point *p = key;
    size_t h = (size_t)p->x;
    h = h * 31 + (size_t)p->y;
    return h;
}

static bool point_equals(const void *a, const void *b)
{
    const Point *pa = a;
    const Point *pb = b;
    return pa->x == pb->x && pa->y == pb->y;
}

static void print_entry(HashMap *map, const Point *key)
{
    HashEntry *entry = hashmap_get(map, key);
    if (entry != NULL)
        printf("  (%d, %d) -> %s\n",
               ((const Point *)entry->key)->x,
               ((const Point *)entry->key)->y,
               (const char *)entry->value);
    else
        printf("  (%d, %d) -> (absent)\n", key->x, key->y);
}

int main(void)
{
    HashMap *map = hashmap_create(sizeof(Point), sizeof(char *),
                                  point_equals, point_hash);
    if (map == NULL)
    {
        printf("failed to create map\n");
        return 1;
    }

    Point origin = {0, 0};
    Point a = {1, 2};
    Point b = {3, 5};

    hashmap_put(map, &origin, "origin");
    hashmap_put(map, &a, "a");
    hashmap_put(map, &b, "b");

    /* Look up with a *different* struct that compares equal. */
    Point query = {1, 2};
    print_entry(map, &query);

    /* Overwrite via an equal-but-distinct key object. */
    Point a2 = {1, 2};
    hashmap_put(map, &a2, "a (updated)");
    print_entry(map, &query);

    /* Remove by value comparison, not pointer identity. */
    Point gone = {3, 5};
    hashmap_remove(map, &gone);
    print_entry(map, &b);

    hashmap_free(map);
    return 0;
}
