#include "hash_map.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pair_list *list_prepend(struct pair_list *list, char *key, char *value)
{
    struct pair_list *new = malloc(sizeof(struct pair_list));
    if (new == NULL)
    {
        return new;
    }

    new->key = key;
    new->value = value;
    new->next = list;
    return new;
}

struct hash_map *hash_map_init(size_t size)
{
    struct hash_map *new = malloc(sizeof(struct hash_map));
    new->data = malloc(size * sizeof(struct pair_list));
    new->size = size;
    new->func = NULL;
    for (size_t i = 0; i < size; i++)
    {
        new->data[i] = NULL;
    }
    return new;
}

// Cherche une cle et retourne sa valeur
char *find(struct pair_list *list, char *key)
{
    struct pair_list *actu = list;
    while (actu != NULL)
    {
        if (strcmp(actu->key, key) == 0)
        {
            return actu->value;
        }
        actu = actu->next;
    }
    return NULL;
}

bool hash_map_insert(struct hash_map *hash_map, char *key, char *value,
                     bool *updated)
{
    *updated = false;
    if (hash_map == NULL)
    {
        return false;
    }
    if (hash_map->size == 0)
    {
        return false;
    }

    size_t h = hash(key);
    size_t ind = h % (hash_map->size);

    struct pair_list *actu = hash_map->data[ind];
    while (actu != NULL)
    {
        if (strcmp(actu->key, key) == 0)
        {
            free(actu->value);
            free(key);
            actu->value = value;
            *updated = true;
            break;
        }
        actu = actu->next;
    }
    if (*updated == false)
    {
        struct pair_list *a = list_prepend(hash_map->data[ind], key, value);
        if (a == NULL)
            return false;
        hash_map->data[ind] = a;
    }
    return true;
}

struct hash_map *hash_map_dup(struct hash_map *old)
{
    struct hash_map *new = hash_map_init(old->size);
    new->func = old->func;
    for (size_t i = 0; i < old->size; i++)
    {
        struct pair_list *actu = old->data[i];
        while (actu != NULL)
        {
            char *cpy_key = calloc(128, 1);
            char *cpy_val = calloc(128, 1);
            strcpy(cpy_key, actu->key);
            strcpy(cpy_val, actu->value);
            bool updated;
            hash_map_insert(new, cpy_key, cpy_val, &updated);
            actu = actu->next;
        }
    }
    return new;
}

void list_destroy(struct pair_list *list)
{
    if (list == NULL)
    {
        return;
    }
    list_destroy(list->next);
    free(list->value);
    free(list->key);
    free(list);
}

void hash_map_free(struct hash_map *hash_map)
{
    if (hash_map == NULL)
    {
        return;
    }

    for (size_t i = 0; i < hash_map->size; i++)
    {
        list_destroy(hash_map->data[i]);
    }
    free(hash_map->data);
    free(hash_map);
}

void list_print(struct pair_list *list)
{
    if (list == NULL)
    {
        return;
    }
    struct pair_list *elem_actu = list;
    if (list != NULL)
    {
        printf("%s: %s", elem_actu->key, elem_actu->value);
        elem_actu = elem_actu->next;
    }
    while (elem_actu != NULL)
    {
        printf(", %s: %s", elem_actu->key, elem_actu->value);
        elem_actu = elem_actu->next;
    }
    printf("\n");
}

void hash_map_dump(struct hash_map *hash_map)
{
    for (size_t i = 0; i < hash_map->size; i++)
    {
        list_print(hash_map->data[i]);
    }
}

char *hash_map_get(struct hash_map *hash_map, char *key)
{
    if (hash_map == NULL)
    {
        return NULL;
    }
    for (size_t i = 0; i < hash_map->size; i++)
    {
        char *res = find(hash_map->data[i], key);
        if (res != NULL)
            return res;
    }
    return NULL;
}

bool hash_map_remove(struct hash_map *hash_map, char *key)
{
    if (hash_map == NULL)
    {
        return false;
    }
    bool res = false;
    for (size_t i = 0; i < hash_map->size; i++)
    {
        if (hash_map->data[i] == NULL)
            continue;
        // La liste actuelle
        struct pair_list *actu = hash_map->data[i];
        struct pair_list *prec = NULL;
        while (actu != NULL)
        {
            if (strcmp(actu->key, key) == 0)
            {
                // Si prec est null, alors cest au premier indice...
                if (prec == NULL)
                {
                    hash_map->data[i] = actu->next;
                    free(actu->key);
                    free(actu->value);
                    free(actu);
                    res = true;
                    break;
                }
                else
                {
                    // Si il n'est pas le premier element...
                    prec->next = actu->next;
                    free(actu->key);
                    free(actu->value);
                    free(actu);
                    res = true;
                    break;
                }
            }
            prec = actu;
            actu = actu->next;
        }
        if (res == true)
            break;
    }
    return res;
}
