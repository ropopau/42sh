#include <stdlib.h>
#include <string.h>

#include "parser.h"

struct varlist *create_varlist(void)
{
    struct varlist *new = malloc(sizeof(struct varlist));
    new->size = 0;
    new->head = NULL;
    new->to_env = 0;
    return new;
}

void append_varlist(struct varlist *varlist, char *key, char *value)
{
    if (varlist->head == NULL)
    {
        struct varlist_item *new = malloc(sizeof(struct varlist_item));

        new->key = key;
        new->value = value;
        new->next = NULL;
        varlist->head = new;
        varlist->size += 1;
        return;
    }

    struct varlist_item *new = malloc(sizeof(struct varlist_item));
    new->key = key;
    new->value = value;
    new->next = NULL;
    struct varlist_item *temp = varlist->head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    varlist->size += 1;
    return;
}

void rec_free(struct varlist_item *items, int only)
{
    if (items == NULL)
        return;
    rec_free(items->next, only);
    if (!only)
    {
        free(items->key);
        free(items->value);
    }
    free(items);
    return;
}

void free_varlist(struct varlist *varlist, int only)
{
    rec_free(varlist->head, only);
    free(varlist);
}
