#include "eval.h"

int execute_while(struct pwhile *pwhile)
{
    int ret = 0;
    while (execute_compound_list(pwhile->cond->cat.u_co_list) == 0)
    {
        ret = execute_compound_list(pwhile->pdo->cat.u_co_list);
    }
    return ret;
}
