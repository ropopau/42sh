#include "eval.h"

void execute_list(struct list *list)
{
    if(list == NULL || list->head == NULL)
        return;
    struct list_item * temp = list->head;
    while(temp != NULL)
    {
        if(temp->item->type == u_simple_command)
        {
            execute_simple_command(temp->item->cat.u_simple_command);
        }
        temp = temp->next;
    }

}
