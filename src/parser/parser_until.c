#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct puntil *create_until(void)
{
    struct puntil *new = malloc(sizeof(struct puntil));
    new->cond = NULL;
    new->pdo = NULL;
    new->redir_list = create_list();
    return new;
}

void free_until(struct puntil *puntil)
{
    if (puntil == NULL)
        return;
    if (puntil->cond != NULL)
    {
        free_compound_list(puntil->cond->cat.u_co_list);
        free(puntil->cond);
    }
    if (puntil->pdo != NULL)
    {
        free_compound_list(puntil->pdo->cat.u_co_list);
        free(puntil->pdo);
    }
    free_list(puntil->redir_list);
    free(puntil);
}
