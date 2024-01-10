#ifndef AST_H
#define AST_H

#include <unistd.h>
#include "parser.h"


enum ast_type
{
    u_list,
    u_simple_command
};


struct simple_command
{
    char **args;
    size_t taille;
};



struct ast
{
    union u_ast
    {
        struct list * u_list;
        struct simple_command * u_simple_com;
    } cat;
    enum ast_type type;
};


struct ast *ast_new(enum ast_type);

#endif // AST_H
