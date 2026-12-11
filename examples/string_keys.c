#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "hashmap.h"

static size_t str_hash(const void *key)
{
    const unsigned char *s = key;
    size_t h = 5381;
    while (*s != '\0')
        h = h * (size_t)33 + (size_t)*s++;
    return h;
}

static bool str_equals(const void *a, const void *b)
{
    return strcmp(a, b) == 0;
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
    const char *words[] = {
        "the", "quick", "brown", "fox", "jumps",
        "over", "the", "lazy", "dog", "the",
    };

    HashMap *map = hashmap_create(sizeof(const char *), sizeof(int),
                                  str_equals, str_hash);
    if (map == NULL)
    {
        printf("failed to create map\n");
        return 1;
    }

    for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); i++)
    {
        HashEntry *entry = hashmap_get(map, words[i]);
        int count = (entry != NULL) ? unbox(entry->value) + 1 : 1;
        hashmap_put(map, words[i], box(count));
    }

    printf("word frequencies (count=%zu):\n", map->count);
    for (size_t i = 0; i < map->capacity; i++)
    {
        HashEntry *entry = &map->entries[i];
        if (entry->state == HM_OCCUPIED)
            printf("  %-6s %d\n", (const char *)entry->key,
                   unbox(entry->value));
    }

    hashmap_free(map);
    return 0;
}
