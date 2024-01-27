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

enum parser_status parse_simple_command(struct ast **res, struct lexer *lexer,
                                        struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    struct varlist *varlist = create_varlist();

    if (parse_prefix(res, lexer, varlist) == PARSER_OK)
    {}
    while (parse_prefix(res, lexer, varlist) == PARSER_OK)
    {}
    token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_NEGA)
    {
        set_to_env(varlist);
        free_varlist(varlist, 0);
        token = lexer_pop(lexer);
        struct ast *temp = ast_new(u_simple_command);
        *res = temp;
        struct simple_command *new = create_simple_command(lexer);
        (*res)->cat.u_simple_command = new;
        (*res)->type = u_simple_command;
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
    *res = ast_new(u_assign);
    set_to_hash(varlist, vars);
    free_varlist(varlist, 1);
    return PARSER_OK;
}
