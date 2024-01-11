#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "ast.h"
#include <string.h>


struct list *create_list(struct lexer *lexer)
{
    struct list *new = malloc(sizeof(struct list));
    new->size = 0;
    new->head = NULL;
    return new;
}


void append_list(struct list *list,struct ast *ast)
{
    if(list->head == NULL)
    {
        struct list_item *new = malloc(sizeof(struct list_item));
        new->item = ast;
        new->next = NULL;
        list->head = new;
        return;
    }
    struct list_item *new = malloc(sizeof(struct list_item));
    new->item = ast;
    new->next = NULL;
    struct list_item * temp = list->head;
    while(temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    return;
}
