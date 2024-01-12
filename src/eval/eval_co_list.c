
#include "eval.h"



int execute_compound_list(struct co_list * list)
{
    if(list == NULL || list->head == NULL)
        return 0;
    struct co_list_item * temp = list->head;
    while(temp->next != NULL)
    {
        if(temp->item->type == u_simple_command)
        {
            execute_simple_command(temp->item->cat.u_simple_command);
        }
        temp = temp->next;
    }
    return execute_simple_command(temp->item->cat.u_simple_command);
}
