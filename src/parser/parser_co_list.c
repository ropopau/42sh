#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "ast.h"
#include <string.h>

struct co_list * create_co_list(void)
{
    struct co_list * new = malloc(sizeof(struct co_list));
    new->size = 0;
    new->head = NULL;
    return new;
}

void co_append_list(struct co_list *list,struct ast *ast)
{
    if(list->head == NULL)
    {
        struct co_list_item *new = malloc(sizeof(struct co_list_item));
        new->item = ast;
        new->next = NULL;
        list->head = new;
        return;
    }
    struct co_list_item *new = malloc(sizeof(struct co_list_item));
    new->item = ast;
    new->next = NULL;
    struct co_list_item * temp = list->head;
    while(temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    return;
}

