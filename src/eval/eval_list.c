#include <stdio.h>

#include "eval.h"
int execute_list(struct list *list)
{
    int ret = 0;
    if (list == NULL || list->head == NULL)
        return -1;
    struct list_item *temp = list->head;
    while (temp != NULL)
    {
        if (temp->item->type == u_simple_command)
        {
            // Verifier si il y a une redirection 

            ret = execute_simple_command(temp->item->cat.u_simple_command);
        }
        if (temp->item->type == u_if)
        {
            ret = execute_if(temp->item->cat.u_if);
        }
        temp = temp->next;
    }
    return ret;
}
