#include "eval.h"


void execute_ast(struct ast * ast)
{
    if(ast == NULL)
        return;
    if(ast->type == u_list)
    {
        execute_list(ast->cat.u_list);
    }
}
