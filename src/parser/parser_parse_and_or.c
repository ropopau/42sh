
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    and_or -> pipeline { ('&&' | '||' ) {'\n'} pipeline} ;

*/

enum parser_status parse_and_or(struct ast **res, struct lexer *lexer,
                                struct hash_map *vars)
{
    struct ast *ltemp = NULL;
    int ope = 0;
    struct token token = lexer_peek(lexer);
    if (parse_pipeline(&ltemp, lexer, vars) == PARSER_OK)
    {
        *res = ast_new(u_and_or);
        struct and_or *new = create_and_or();
        (*res)->cat.u_and_or = new;
        (*res)->type = u_and_or;
        append_and_or(new, ltemp, ope);
        token = lexer_peek(lexer);
        while (token.type == TOKEN_OP)
        {
            if (strcmp(token.value, "&&") == 0)
                ope = 1;
            else
                ope = 0;
            lexer_pop(lexer);
            token = lexer_peek(lexer);
            while (token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
            }
            struct ast *rtemp = NULL;
            if (parse_pipeline(&rtemp, lexer, vars) == PARSER_OK)
            {
                append_and_or(new, rtemp, ope);
                token = lexer_peek(lexer);
            }
            else
            {
                free_and_or(new);
                free(*res);
                return PARSER_UNEXPECTED_TOKEN;
            }
        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
