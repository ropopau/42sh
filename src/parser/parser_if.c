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

