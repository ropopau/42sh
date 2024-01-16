#include "eval.h"

int execute_ast(struct ast *ast)
{
    if (ast == NULL)
        return 2;
    
    if (ast->type == u_list)
    {
        int ret = (execute_list(ast->cat.u_list) == 0) ? 0 : 2;
        return ret;
    }
    return 2;
}
