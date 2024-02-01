#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct co_list *create_co_list(void)
{
    struct co_list *new = malloc(sizeof(struct co_list));
    new->size = 0;
    new->head = NULL;
    new->is_subshell = 0;
    new->redir_list = create_list();
    return new;
}

void co_append_list(struct co_list *list, struct ast *ast)
{
    if (list->head == NULL)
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
    struct co_list_item *temp = list->head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new;
    return;
}

void free_compound_list(struct co_list *list)
{
    if (list == NULL)
        return;
    if (list->head == NULL)
    {
        free(list);
        return;
    }
    struct co_list_item *temp = list->head;
    while (temp != NULL)
    {
        if (temp->item->type == u_simple_command)
        {
            free_simple_command(temp->item->cat.u_simple_command);
        }
        if (temp->item->type == u_pipe)
        {
            free_list(temp->item->cat.u_pipe);
        }
        if (temp->item->type == u_and_or)
        {
            free_and_or(temp->item->cat.u_and_or);
        }
        if (temp->item->type == u_while)
        {
            free_while(temp->item->cat.u_while);
        }
        if (temp->item->type == u_until)
        {
            free_until(temp->item->cat.u_until);
        }
        if (temp->item->type == u_for)
        {
            free_for(temp->item->cat.u_for);
        }
        if (temp->item->type == u_var_and_redir)
        {
            free_var_and_redir(temp->item->cat.u_var_and_redir);
        }
        free(temp->item);
        struct co_list_item *temp_free = temp->next;
        free(temp);
        temp = temp_free;
    }
    free_list(list->redir_list);
    free(list);
}
