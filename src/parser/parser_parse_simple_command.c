#define _POSIX_C_SOURCE 200112L
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    simple_command  = prefix { prefix }
                    | { prefix }WORD { element } ;

*/

void set_to_env(struct varlist *varlist)
{
    struct varlist_item *actu = varlist->head;
    while (actu != NULL)
    {
        setenv(actu->key, actu->value, 1);
        actu = actu->next;
    }
}

// a=2 --> a=3
void set_to_hash(struct varlist *varlist, struct hash_map *vars)
{
    struct varlist_item *actu = varlist->head;
    while (actu != NULL)
    {
        bool updated;
        hash_map_insert(vars, actu->key, actu->value, &updated);
        actu = actu->next;
    }
}

void append_temp_list(struct list *temp_list, struct simple_command *new)
{
    if (temp_list->head == NULL)
        return;
    struct list_item *temp = temp_list->head;
    while (temp != NULL)
    {
        append_list(new->redir_list, temp->item);
        struct list_item *free_temp = temp;
        temp = temp->next;
        free(free_temp);
    }
}

struct ast *create_ast_bis(struct ast *first_prefix, struct list *temp_list,
                           struct ast **res)
{
    if (first_prefix->type == u_assign)
    {
        *res = first_prefix;
        free(temp_list);
    }
    if (first_prefix->type == u_redir)
    {
        *res = ast_new(u_redir_list);

        (*res)->cat.u_redir_list = temp_list;
    }
    return *res;
}

enum parser_status parse_simple_command(struct ast **res, struct lexer *lexer,
                                        struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    struct varlist *varlist = create_varlist();

    struct list *temp_list = create_list();

    struct ast *first_prefix = NULL;
    if (parse_prefix(&first_prefix, lexer, varlist) == PARSER_OK)
    {
        if (first_prefix->type == u_redir)
        {
            append_list(temp_list, first_prefix);
        }
    }
    struct ast *temp_prefix = NULL;
    while (parse_prefix(&temp_prefix, lexer, varlist) == PARSER_OK)
    {
        if (first_prefix->type == u_redir)
        {
            append_list(temp_list, temp_prefix);
            temp_prefix = NULL;
        }
    }
    token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_NEGA)
    {
        set_to_env(varlist);
        free_varlist(varlist, 0);
        token = lexer_pop(lexer);
        struct ast *temp = ast_new(u_simple_command);
        *res = temp;
        struct simple_command *new = create_simple_command(lexer);
        append_temp_list(temp_list, new);
        free(temp_list);
        (*res)->cat.u_simple_command = new;
        while (parse_element(res, lexer) == PARSER_OK)
        {}
        if (lexer->current_tok.type == TOKEN_REDIR)
        {
            free_simple_command(new);
            free(*res);
            return PARSER_UNEXPECTED_TOKEN;
        }
        return PARSER_OK;
    }
    *res = create_ast_bis(first_prefix, temp_list, res);
    set_to_hash(varlist, vars);
    free_varlist(varlist, 1);
    return PARSER_OK;
}
