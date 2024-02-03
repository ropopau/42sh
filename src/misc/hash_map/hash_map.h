#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>
#include <stddef.h>

#include "../../parser/parser.h"
struct pair_list
{
    char *key;
    char *value;
    struct pair_list *next;
};

struct hash_map
{
    struct pair_list **data;
    size_t size;
    struct hash_map_func *func;
};

struct pair_list_func
{
    char *key;
    struct ast *value;
    struct pair_list_func *next;
};

struct hash_map_func
{
    struct pair_list_func **data;
    size_t size;
};

extern struct hash_map *vars;

size_t hash(const char *str);
struct hash_map *hash_map_init(size_t size);
bool hash_map_insert(struct hash_map *hash_map, char *key, char *value,
                     bool *updated);
void hash_map_free(struct hash_map *hash_map);
void hash_map_dump(struct hash_map *hash_map);
char *hash_map_get(struct hash_map *hash_map, char *key);
bool hash_map_remove(struct hash_map *hash_map, char *key);

struct hash_map *hash_map_dup(struct hash_map *old);

struct hash_map_func *hash_map_func_init(size_t size);
bool hash_map_func_insert(struct hash_map_func *hash_map, char *key,
                          struct ast *value, bool *updated);
void hash_map_func_free(struct hash_map_func *hash_map);
struct ast *hash_map_func_get(struct hash_map_func *hash_map, char *key);
bool hash_map_func_remove(struct hash_map_func *hash_map, char *key);

#endif /* ! HASH_MAP_H */
