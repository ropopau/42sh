
#include "eval.h"

int execute_compound_list(struct co_list *list)
{
    if (list == NULL || list->head == NULL)
        return 0;
    struct co_list_item *temp = list->head;
    while (temp->next != NULL)
    {
        if (temp->item->type == u_simple_command)
        {
            execute_simple_command(temp->item->cat.u_simple_command);
        }
        if (temp->item->type == u_if)
        {
            execute_if(temp->item->cat.u_if);
        }
        temp = temp->next;
    }
    if (temp->item->type == u_simple_command)
        return execute_simple_command(temp->item->cat.u_simple_command);
    else if (temp->item->type == u_if)
            execute_if(temp->item->cat.u_if);
    return 0;
}
