#include "eval.h"

int execute_if(struct pif *pif)
{
    if(execute_compound_list(pif->cond->cat.u_co_list) == 1)
    {
        return execute_compound_list(pif->then->cat.u_co_list);
    }
    else if (pif->elif != NULL)
    {

        if(pif->elif->type == u_co_list)
        {
            return execute_compound_list(pif->elif->cat.u_co_list);
        }
        else
        {
            return execute_if(pif->elif->cat.u_if);
        }
    }
    return 0;
}

