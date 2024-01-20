
#include "eval.h"

int execute_compound_list(struct co_list *list)
{
    if (list == NULL || list->head == NULL)
        return 0;
    struct co_list_item *temp = list->head;
    while (temp->next != NULL)
    {
        if (temp->item->type == u_and_or)
        {
            execute_and_or(temp->item->cat.u_and_or);
        }
        if (temp->item->type == u_simple_command)
        {
            execute_simple_command(temp->item->cat.u_simple_command);
        }
        if (temp->item->type == u_if)
        {
            execute_if(temp->item->cat.u_if);
        }
        if (temp->item->type == u_while)
        {
            execute_while(temp->item->cat.u_while);
        }
        if (temp->item->type == u_until)
        {
            execute_until(temp->item->cat.u_until);
        }
        if (temp->item->type == u_pipe)
        {
            execute_pipe(temp->item->cat.u_pipe);
        }
        temp = temp->next;
    }
    if (temp->item->type == u_simple_command)
        return execute_simple_command(temp->item->cat.u_simple_command);
    else if (temp->item->type == u_pipe)
        return execute_pipe(temp->item->cat.u_pipe);
    else if (temp->item->type == u_and_or)
        return execute_and_or(temp->item->cat.u_and_or);


    else if (temp->item->type == u_if)
        return execute_if(temp->item->cat.u_if);
    else if (temp->item->type == u_while)
        return execute_while(temp->item->cat.u_while);
    else if (temp->item->type == u_until)
        return execute_until(temp->item->cat.u_until);

    return 0;
}
