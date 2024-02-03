#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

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

void free_func(struct func *func)
{
    if (func == NULL)
        return;
    if (func->is_subshell == 1)
    {
        if (func->body->type == u_co_list)
        {
            free_compound_list(func->body->cat.u_co_list);
        }

        if (func->body->type == u_if)
        {
            free_if(func->body->cat.u_if);
        }
        if (func->body->type == u_while)
        {
            free_while(func->body->cat.u_while);
        }
        if (func->body->type == u_until)
        {
            free_until(func->body->cat.u_until);
        }
        if (func->body->type == u_for)
        {
            free_for(func->body->cat.u_for);
        }
        free(func->body);
        free(func->name);
    }
    free(func);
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
        else if (temp->item->type == u_var_and_redir)
        {
            free_var_and_redir(temp->item->cat.u_var_and_redir);
        }
        else if (temp->item->type == u_func)
        {
            free_func(temp->item->cat.u_func);
        }
        else if (temp->item->type == u_redir)
        {
            free_redir(temp->item->cat.u_redir);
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
