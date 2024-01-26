#include "eval.h"

int execute_ast(struct ast *ast, struct hash_map *vars)
{
    if (ast == NULL)
        return 2;
    if (ast->type == u_list)
    {
        int ret = execute_list(ast->cat.u_list, vars);
        return ret;
    }
    return 2;
}
