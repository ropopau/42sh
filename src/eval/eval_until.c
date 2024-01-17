#include "eval.h"

int execute_until(struct puntil *puntil)
{
    int ret = 0;
    while (execute_compound_list(puntil->cond->cat.u_co_list) != 0)
    {
        ret = execute_compound_list(puntil->pdo->cat.u_co_list);
    }
    return ret;
}
