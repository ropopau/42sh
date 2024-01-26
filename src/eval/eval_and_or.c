#include "eval.h"

int execute_and_or(struct and_or *list, struct hash_map *vars)
{
    int ret = 0;
    if (list == NULL || list->head == NULL)
        return -1;
    struct and_or_item *temp = list->head;
    ret = execute_pipe(temp->item->cat.u_pipe, vars);
    temp = temp->next;
    while (temp != NULL)
    {
        if (temp->op == 1) // and
        {    
            if (ret == 0)
                ret = execute_pipe(temp->item->cat.u_list, vars);
        }
        else    // or
        {
            if (ret > 0)
                ret = execute_pipe(temp->item->cat.u_list, vars);
        }

        temp = temp->next;
    }
    return ret;
}
