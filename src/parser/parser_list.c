#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct varlist *create_varlist(void)
{
    struct varlist *new = malloc(sizeof(struct varlist));
    new->size = 0;
    new->head = NULL;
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

struct list *create_list(void)
{
    struct list *new = malloc(sizeof(struct list));
    new->size = 0;
    new->head = NULL;
    new->neg = NULL;
    return new;
}

void append_list(struct list *list, struct ast *ast)
{
    if (list->head == NULL)
    {
        struct list_item *new = malloc(sizeof(struct list_item));
        new->item = ast;
        new->next = NULL;
        list->head = new;
        list->size += 1;
        return;
    }
    struct list_item *new = malloc(sizeof(struct list_item));
    new->item = ast;
    new->next = NULL;
    struct list_item *temp = list->head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    list->size += 1;
    return;
}

void free_list(struct list *list)
{
    if (list == NULL)
        return;
    if (list->head == NULL)
    {
        free(list);
        return;
    }
    struct list_item *temp = list->head;
    while (temp != NULL)
    {
        if (temp->item->type == u_simple_command)
        {
            free_simple_command(temp->item->cat.u_simple_command);
        }
        else if (temp->item->type == u_co_list)
        {
            free_compound_list(temp->item->cat.u_co_list);
        }
        else if (temp->item->type == u_pipe)
        {
            free_list(temp->item->cat.u_pipe);
        }
        else if (temp->item->type == u_and_or)
        {
            free_and_or(temp->item->cat.u_and_or);
        }
        else if (temp->item->type == u_if)
        {
            free_if(temp->item->cat.u_if);
        }
        else if (temp->item->type == u_while)
        {
            free_while(temp->item->cat.u_while);
        }
        else if (temp->item->type == u_until)
        {
            free_until(temp->item->cat.u_until);
        }
        else if (temp->item->type == u_redir)
        {
            free_redir(temp->item->cat.u_redir);
        }
        else if (temp->item->type == u_assign)
        {}
        else if (temp->item->type == u_redir_list)
        {
            free_list(temp->item->cat.u_redir_list);
        }
        else if (temp->item->type == u_for)
        {
            free_for(temp->item->cat.u_for);
        }
        free(temp->item);
        struct list_item *temp_free = temp->next;
        free(temp);
        temp = temp_free;
    }
    if (list->neg != NULL)
        free(list->neg);
    free(list);
}
