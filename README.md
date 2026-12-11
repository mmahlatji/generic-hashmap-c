# hashmap

A generic hash map in C, built as part of learning modern C. Open addressing,
quadratic probing, dynamic resizing, and tombstone deletion.

## Design

- **Generic keys/values**: stored as `void *` pointers. Keys and values are
  *borrowed*, not copied — the caller owns their lifetime.
- **Open addressing with quadratic probing** (`(index + i*i) % capacity`).
- **Three slot states** (`HashEntryState`): `HM_EMPTY`, `HM_OCCUPIED`,
  `HM_TOMBSTONE`. Deletion marks a tombstone so it never breaks a probe chain;
  tombstones are reused by the next insert and dropped on resize.
- **Dynamic capacity**: grows when the *physical* fill (live entries +
  tombstones) hits `LOAD_FACTOR_LIMIT` (0.45), shrinks back down when sparse.
  Capacity is always prime, which quadratic probing requires.
- `count` = live (occupied) entries; `load_factor` reflects physical fill.

## API

```c
HashMap *hashmap_create(size_t key_size, size_t value_size,
                        EqualsFunction equals_fn, HashFunction hash_fn);
bool      hashmap_put(HashMap *map, const void *key, const void *value);
HashEntry *hashmap_get(HashMap *map, const void *key);
HashEntry *hashmap_remove(HashMap *map, const void *key);
void      hashmap_free(HashMap *map);
```

`key_size` / `value_size` are reserved (unused): the map stores pointers, not
copies. Pass any value for now.

## Build

```sh
make            # build all examples into build/
make run        # build + run examples/int_keys.c
make examples   # build + run every example
make check      # build + run under ASan/UBSan
make clean      # remove build/
```

## Examples

- `examples/int_keys.c` — integer keys: put/get, overwrite, remove, and resize.
- `examples/string_keys.c` — string keys: a word-frequency counter.
- `examples/struct_keys.c` — struct keys: hashing/equality over struct fields.
- `examples/resize_demo.c` — growth, tombstone compaction, and shrink, with stats.
