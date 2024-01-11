#ifndef AST_H
#define AST_H

#include <unistd.h>


enum ast_type
{
    u_list,
    u_simple_command
};

struct list
{
    struct list_item *head;
    size_t size;
};

struct list_item
{
    struct list_item *next;
    struct ast * item;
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
        struct simple_command * u_simple_command;
    } cat;
    enum ast_type type;
    struct ast *next;
};


struct ast *ast_new(enum ast_type);
void free_ast(struct ast *ast);
void free_list(struct list *list);
void free_simple_command(struct simple_command *res);
#endif // AST_H
