#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "ast.h"
#include <string.h>

struct pif * create_if(void)
{
    struct pif * new = malloc(sizeof(struct pif));
    new->cond = NULL;
    new->then = NULL;
    new->elif = NULL;
    return new;
}

void free_if(struct pif *pif)
{
    if (pif == NULL)
        return;
    free_compound_list(pif->cond->cat.u_co_list);
    free(pif->cond);
    free_compound_list(pif->then->cat.u_co_list);
    free(pif->then);
    if(pif->elif != NULL)
    {
        if(pif->elif->type == u_co_list)
            free_compound_list(pif->elif->cat.u_co_list);
        else
            free_if(pif->elif->cat.u_if);
        free(pif->elif);
    }
    free(pif);


}
