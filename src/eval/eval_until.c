#include "eval.h"

int execute_until(struct puntil *puntil, struct hash_map *vars)
{
    int ret = 0;
    while (execute_compound_list(puntil->cond->cat.u_co_list, vars) != 0)
    {
        ret = execute_compound_list(puntil->pdo->cat.u_co_list, vars);
    }
    return ret;
}
