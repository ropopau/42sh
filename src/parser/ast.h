#ifndef AST_H
#define AST_H

#include <unistd.h>

enum ast_type
{
    u_redir,
    u_if,
    u_co_list,
    u_list,
    u_simple_command
};

enum redir_type{
    simple_right = 0,
    simple_left,
    double_right,
    right_esper,
    left_esper,
    right_pipe,
    both
};

struct redir{
    int nb;
    enum redir_type type;
};

struct co_list
{
    struct co_list_item *head;
    size_t size;
};

struct co_list_item
{
    struct co_list_item *next;
    struct ast *item;
};

struct pif
{
    struct ast *cond;
    struct ast *then;
    struct ast *elif;
};

struct list
{
    struct list_item *head;
    size_t size;
};

struct list_item
{
    struct list_item *next;
    struct ast *item;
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
        struct pif *u_if;
        struct co_list *u_co_list;
        struct list *u_list;
        struct simple_command *u_simple_command;
        struct redir *u_redir;
    } cat;
    enum ast_type type;
    struct ast *next;
};

struct ast *ast_new(enum ast_type);
void free_ast(struct ast *ast);
void free_list(struct list *list);
void free_simple_command(struct simple_command *res);
#endif // AST_H
