#ifndef AST_H
#define AST_H

#include <unistd.h>

enum ast_type
{
    u_func,
    u_redir,
    u_if,
    u_co_list,
    u_list,
    u_simple_command,
    u_pipe,
    u_nega,
    u_while,
    u_until,
    u_and_or,
    u_varlist,
    u_redir_list,
    u_for,
    u_var_and_redir
};

struct redir
{
    int ionumber;
    char *file;
    char *value;
};

struct pfor
{
    char *name;
    struct ast *range;
    struct ast *pdo;
};

struct co_list
{
    struct co_list_item *head;
    size_t size;
    struct list *redir_list;
    int is_subshell;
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
    struct list *redir_list;
};

struct pwhile
{
    struct ast *cond;
    struct ast *pdo;
    struct list *redir_list;
};

struct puntil
{
    struct ast *cond;
    struct ast *pdo;
    struct list *redir_list;
};

struct list
{
    struct list_item *head;
    size_t size;
    struct ast *neg;
};

struct list_item
{
    struct list_item *next;
    struct ast *item;
};

struct and_or
{
    struct and_or_item *head;
    size_t size;
};

struct and_or_item
{
    struct and_or_item *next;
    struct ast *item;
    int op;
};

struct simple_command
{
    char **args;
    size_t taille;
    struct list *redir_list;
    struct varlist *varlist;
};

struct var_and_redir
{
    struct list *redir_list;
    struct varlist *varlist;
};

struct varlist_item
{
    struct varlist_item *next;
    char *key;
    char *value;
};

struct varlist
{
    struct varlist_item *head;
    size_t size;
    int to_env;
};

struct func
{
    char *name;
    struct ast *body;
    int is_subshell;
};
struct ast
{
    union u_ast
    {
        struct func *u_func;
        struct redir *u_redir;
        struct pif *u_if;
        struct co_list *u_co_list;
        struct list *u_list;
        struct simple_command *u_simple_command;
        struct list *u_pipe;
        struct pwhile *u_while;
        struct puntil *u_until;
        struct and_or *u_and_or;
        struct list *u_redir_list;
        struct pfor *u_for;
        struct varlist *u_varlist;
        struct var_and_redir *u_var_and_redir;
    } cat;
    enum ast_type type;
};

struct ast *ast_new(enum ast_type);
void free_ast(struct ast *ast);
void free_list(struct list *list);
void free_simple_command(struct simple_command *res);
#endif // AST_H
