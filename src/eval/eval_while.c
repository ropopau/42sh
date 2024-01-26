#include "eval.h"

int execute_while(struct pwhile *pwhile, struct hash_map *vars)
{
    int ret = 0;
    while (execute_compound_list(pwhile->cond->cat.u_co_list, vars) == 0)
    {
        ret = execute_compound_list(pwhile->pdo->cat.u_co_list, vars);
    }
    return ret;
}
