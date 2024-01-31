#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct pfor *create_for(void)
{
    struct pfor *new = malloc(sizeof(struct pfor));
    new->name = NULL;
    new->range = NULL;
    new->pdo = NULL;
    return new;
}

void free_for(struct pfor *pfor)
{
    if (pfor == NULL)
        return;
    if (pfor->range != NULL)
    {
        free_simple_command(pfor->range->cat.u_simple_command);
        free(pfor->range);
    }
    if (pfor->pdo != NULL)
    {
        free_compound_list(pfor->pdo->cat.u_co_list);
        free(pfor->pdo);
    }
    free(pfor);
}
