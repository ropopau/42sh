#include "ast.h"

#include <err.h>
#include <stdlib.h>

#include "parser.h"

struct ast *ast_new(enum ast_type type)
{
    struct ast *new = calloc(1, sizeof(struct ast));
    if (!new)
        return NULL;
    new->type = type;
    return new;
}
void free_ast(struct ast *ast)
{
    if (ast->type == u_simple_command)
    {
        free_simple_command(ast->cat.u_simple_command);
    }
    if (ast->type == u_list)
    {
        free_list(ast->cat.u_list);
        free(ast);
    }
}
