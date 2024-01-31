#include <stdio.h>

#include "eval.h"
int execute_list(struct list *list, struct hash_map *vars)
{
    int ret = 0;
    if (list == NULL || list->head == NULL)
        return -1;
    struct list_item *temp = list->head;
    while (temp != NULL)
    {
        if (temp->item->type == u_and_or)
        {
            ret = execute_and_or(temp->item->cat.u_and_or, vars);
        }
        if (temp->item->type == u_simple_command)
        {
            ret =
                execute_simple_command(temp->item->cat.u_simple_command, vars);
        }
        if (temp->item->type == u_if)
        {
            ret = execute_if(temp->item->cat.u_if, vars);
        }
        if (temp->item->type == u_while)
        {
            ret = execute_while(temp->item->cat.u_while, vars);
        }
        if (temp->item->type == u_until)
        {
            ret = execute_until(temp->item->cat.u_until, vars);
        }
        if (temp->item->type == u_pipe)
        {
            ret = execute_pipe(temp->item->cat.u_pipe, vars);
        }
        if (temp->item->type == u_for)
        {
            ret = execute_for(temp->item->cat.u_for, vars);
        }
        temp = temp->next;
    }
    return ret;
}
