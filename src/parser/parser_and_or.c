#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct and_or *create_and_or(void)
{
    struct and_or *new = malloc(sizeof(struct and_or));
    new->size = 0;
    new->head = NULL;
    return new;
}

void append_and_or(struct and_or *list, struct ast *ast, int ope)
{
    if (list->head == NULL)
    {
        struct and_or_item *new = malloc(sizeof(struct and_or_item));
        new->item = ast;
        new->next = NULL;
        new->op = ope;
        list->head = new;
        return;
    }
    struct and_or_item *new = malloc(sizeof(struct and_or_item));
    new->item = ast;
    new->next = NULL;
    new->op = ope;
    struct and_or_item *temp = list->head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    return;
}

void free_and_or(struct and_or *list)
{
    if (list == NULL)
        return;
    if (list->head == NULL)
    {
        free(list);
        return;
    }
    struct and_or_item *temp = list->head;
    while (temp != NULL)
    {
        if (temp->item->type == u_pipe)
        {
            free_list(temp->item->cat.u_pipe);
            free(temp->item);
        }
        struct and_or_item *temp_free = temp->next;
        free(temp);
        temp = temp_free;
    }
    free(list);
}
