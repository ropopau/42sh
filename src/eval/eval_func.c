#include <stdlib.h>

#include "eval.h"


int execute_func ( struct func * func , struct hash_map * vars)
{
    bool updated;
    return hash_map_func_insert(vars->func, func->name,func->body,&updated);

}
int execute_type_func(struct ast * ast ,struct hash_map *vars)
{
    int ret = 0;
    if (ast->type == u_if)
    {
        ret = execute_if(ast->cat.u_if,vars);
    }
    if (ast->type == u_co_list)
    {
        ret = execute_compound_list(ast->cat.u_co_list,vars);
    }
    if (ast->type == u_for)
    {
        ret = execute_for(ast->cat.u_for,vars);
    }
    if (ast->type == u_while)
    {
        ret = execute_while(ast->cat.u_while,vars);
    }
    if (ast->type == u_until)
    {
        ret = execute_until(ast->cat.u_until,vars);
    }
    return ret;
}
