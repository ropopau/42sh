#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    compound_list =
    {'\n'} and_or { ( ';' | '\n') {'\n'} and_or } [';'] {'\n'} ;

*/

enum parser_status parse_compound_list(struct ast **res, struct lexer *lexer,
                                       struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    while (token.type == TOKEN_BN)
    {
        lexer_pop(lexer);
        token = lexer_peek(lexer);
    }

    struct ast *ltemp = NULL;
    if (parse_and_or(&ltemp, lexer, vars) == PARSER_OK)
    {
        *res = ast_new(u_co_list);
        struct co_list *new = create_co_list();
        (*res)->cat.u_co_list = new;
        (*res)->type = u_co_list;
        co_append_list(new, ltemp);

        token = lexer_peek(lexer);
        while (token.type == TOKEN_PV || token.type == TOKEN_BN)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
            while (token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
            }
            struct ast *rtemp = NULL;
            if (parse_and_or(&rtemp, lexer, vars) == PARSER_OK)
            {
                co_append_list(new, rtemp);
                token = lexer_peek(lexer);
            }
            else
                return PARSER_OK;
        }
        token = lexer_peek(lexer);
        if (token.type == TOKEN_PV)
        {
            lexer_pop(lexer);
        }
        token = lexer_peek(lexer);
        while (token.type == TOKEN_BN)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
