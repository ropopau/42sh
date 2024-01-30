#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct pif *create_if(void)
{
    struct pif *new = malloc(sizeof(struct pif));
    new->cond = NULL;
    new->then = NULL;
    new->elif = NULL;
    new->redir_list = create_list();
    return new;
}

void free_if(struct pif *pif)
{
    if (pif == NULL)
        return;
    if (pif->cond != NULL)
    {
        free_compound_list(pif->cond->cat.u_co_list);
        free(pif->cond);
    }
    if (pif->then != NULL)
    {
        free_compound_list(pif->then->cat.u_co_list);
        free(pif->then);
    }
    if (pif->elif != NULL)
    {
        if (pif->elif->type == u_co_list)
            free_compound_list(pif->elif->cat.u_co_list);
        else
            free_if(pif->elif->cat.u_if);
        free(pif->elif);
    }
    free_list(pif->redir_list);
    free(pif);
}
