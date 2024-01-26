#include "eval.h"

int execute_if(struct pif *pif, struct hash_map *vars)
{
    if (execute_compound_list(pif->cond->cat.u_co_list, vars) == 0)
    {
        return execute_compound_list(pif->then->cat.u_co_list, vars);
    }
    else if (pif->elif != NULL)
    {
        if (pif->elif->type == u_co_list)
        {
            return execute_compound_list(pif->elif->cat.u_co_list, vars);
        }
        else
        {
            return execute_if(pif->elif->cat.u_if, vars);
        }
    }
    return 0;
}
