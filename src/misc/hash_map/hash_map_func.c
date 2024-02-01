#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"

struct pair_list_func *list_func_prepend(struct pair_list_func *list, char *key,
                                         struct ast *value)
{
    struct pair_list_func *new = malloc(sizeof(struct pair_list_func));
    if (new == NULL)
    {
        return new;
    }

    new->key = key;
    new->value = value;
    new->next = list;
    return new;
}

struct hash_map_func *hash_map_func_init(size_t size)
{
    struct hash_map_func *new = malloc(sizeof(struct hash_map_func));
    new->data = malloc(size * sizeof(struct pair_list_func));
    new->size = size;
    for (size_t i = 0; i < size; i++)
    {
        new->data[i] = NULL;
    }
    return new;
}

struct ast *find_func(struct pair_list_func *list, char *key)
{
    struct pair_list_func *actu = list;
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

bool hash_map_func_insert(struct hash_map_func *hash_map_func, char *key,
                          struct ast *value, bool *updated)
{
    *updated = false;
    if (hash_map_func == NULL)
    {
        return false;
    }
    if (hash_map_func->size == 0)
    {
        return false;
    }

    size_t h = hash(key);
    size_t ind = h % (hash_map_func->size);

    struct pair_list_func *actu = hash_map_func->data[ind];
    while (actu != NULL)
    {
        if (strcmp(actu->key, key) == 0)
        {
            free(actu->value); // free ast ?
            free(key);
            actu->value = value;
            *updated = true;
            break;
        }
        actu = actu->next;
    }
    if (*updated == false)
    {
        struct pair_list_func *a =
            list_func_prepend(hash_map_func->data[ind], key, value);
        if (a == NULL)
            return false;
        hash_map_func->data[ind] = a;
    }
    return true;
}

void list_func_destroy(struct pair_list_func *list)
{
    if (list == NULL)
    {
        return;
    }
    list_func_destroy(list->next);
    if (list->value->type == u_if)
    {
        free_if(list->value->cat.u_if);
    }
    if (list->value->type == u_co_list)
    {
        free_compound_list(list->value->cat.u_co_list);
    }
    if (list->value->type == u_while)
    {
        free_while(list->value->cat.u_while);
    }
    if (list->value->type == u_until)
    {
        free_until(list->value->cat.u_until);
    }
    if (list->value->type == u_for)
    {
        free_for(list->value->cat.u_for);
    }
    free(list->value);
    free(list->key);
    free(list);
}

void hash_map_func_free(struct hash_map_func *hash_map_func)
{
    if (hash_map_func == NULL)
    {
        return;
    }

    for (size_t i = 0; i < hash_map_func->size; i++)
    {
        list_func_destroy(hash_map_func->data[i]);
    }
    free(hash_map_func->data);
    free(hash_map_func);
}

struct ast *hash_map_func_get(struct hash_map_func *hash_map_func, char *key)
{
    if (hash_map_func == NULL)
    {
        return NULL;
    }
    for (size_t i = 0; i < hash_map_func->size; i++)
    {
        struct ast *res = find_func(hash_map_func->data[i], key);
        if (res != NULL)
            return res;
    }
    return NULL;
}

bool hash_map_func_remove(struct hash_map_func *hash_map_func, char *key)
{
    if (hash_map_func == NULL)
    {
        return false;
    }
    bool res = false;
    for (size_t i = 0; i < hash_map_func->size; i++)
    {
        if (hash_map_func->data[i] == NULL)
            continue;
        // La liste actuelle
        struct pair_list_func *actu = hash_map_func->data[i];
        struct pair_list_func *prec = NULL;
        while (actu != NULL)
        {
            if (strcmp(actu->key, key) == 0)
            {
                // Si prec est null, alors cest au premier indice...
                if (prec == NULL)
                {
                    hash_map_func->data[i] = actu->next;
                    free(actu->key);
                    free(actu->value); // free ast
                    free(actu);
                    res = true;
                    break;
                }
                else
                {
                    // Si il n'est pas le premier element...
                    prec->next = actu->next;
                    free(actu->key);
                    free(actu->value); // free ast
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
