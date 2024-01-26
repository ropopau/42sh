
#include "eval.h"

int execute_compound_list(struct co_list *list, struct hash_map *vars)
{
    if (list == NULL || list->head == NULL)
        return 0;
    struct co_list_item *temp = list->head;
    while (temp->next != NULL)
    {
        if (temp->item->type == u_and_or)
        {
            execute_and_or(temp->item->cat.u_and_or, vars);
        }
        if (temp->item->type == u_simple_command)
        {
            execute_simple_command(temp->item->cat.u_simple_command, vars);
        }
        if (temp->item->type == u_if)
        {
            execute_if(temp->item->cat.u_if, vars);
        }
        if (temp->item->type == u_while)
        {
            execute_while(temp->item->cat.u_while, vars);
        }
        if (temp->item->type == u_until)
        {
            execute_until(temp->item->cat.u_until, vars);
        }
        if (temp->item->type == u_pipe)
        {
            execute_pipe(temp->item->cat.u_pipe, vars);
        }
        temp = temp->next;
    }
    if (temp->item->type == u_simple_command)
        return execute_simple_command(temp->item->cat.u_simple_command, vars);
    else if (temp->item->type == u_pipe)
        return execute_pipe(temp->item->cat.u_pipe, vars);
    else if (temp->item->type == u_and_or)
        return execute_and_or(temp->item->cat.u_and_or, vars);

    else if (temp->item->type == u_if)
        return execute_if(temp->item->cat.u_if, vars);
    else if (temp->item->type == u_while)
        return execute_while(temp->item->cat.u_while, vars);
    else if (temp->item->type == u_until)
        return execute_until(temp->item->cat.u_until, vars);

    return 0;
}
