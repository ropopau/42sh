#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    else_clause = 'else' compound_list
                | 'elif' compound_list 'then' compound_list [else_clause]

*/

enum parser_status parse_else_clause(struct ast **res, struct lexer *lexer,
                                     struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_ELSE)
    {
        lexer_pop(lexer);

        if (parse_compound_list(res, lexer, vars) == PARSER_OK)
        {
            return PARSER_OK;
        }
    }
    else if (token.type == TOKEN_ELIF)
    {
        lexer_pop(lexer);
        struct ast *ltemp = NULL;
        if (parse_compound_list(&ltemp, lexer, vars) == PARSER_OK)
        {
            *res = ast_new(u_if);
            struct pif *new = create_if();
            new->cond = ltemp;
            (*res)->cat.u_if = new;
            (*res)->type = u_if;
            token = lexer_peek(lexer);
            if (token.type == TOKEN_THEN)
            {
                lexer_pop(lexer);
                struct ast *rtemp = NULL;
                if (parse_compound_list(&rtemp, lexer, vars) == PARSER_OK)
                {
                    new->then = rtemp;
                    struct ast *etemp = NULL;
                    if (parse_else_clause(&etemp, lexer, vars) == PARSER_OK)
                    {
                        new->elif = etemp;
                    }
                    return PARSER_OK;
                }
            }
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
