#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct pwhile *create_while(void)
{
    struct pwhile *new = malloc(sizeof(struct pwhile));
    new->cond = NULL;
    new->pdo = NULL;
    return new;
}

void free_while(struct pwhile *pwhile)
{
    if (pwhile == NULL)
        return;
    if (pwhile->cond != NULL)
    {
        free_compound_list(pwhile->cond->cat.u_co_list);
        free(pwhile->cond);
    }
    if (pwhile->pdo != NULL)
    {
        free_compound_list(pwhile->pdo->cat.u_co_list);
        free(pwhile->pdo);
    }
    free(pwhile);
}
