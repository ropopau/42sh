#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

enum parser_status parse_rule_until(struct ast **res, struct lexer *lexer,
                                    struct hash_map *vars)
{
    struct ast *ltemp = NULL;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_UNTIL)
    {
        lexer_pop(lexer);
        if (parse_compound_list(&ltemp, lexer, vars) == PARSER_OK)
        {
            *res = ast_new(u_until);
            struct puntil *new = create_until();
            new->cond = ltemp;
            (*res)->cat.u_until = new;
            (*res)->type = u_until;
            token = lexer_peek(lexer);
            if (token.type == TOKEN_DO)
            {
                lexer_pop(lexer);
                struct ast *rtemp = NULL;
                if (parse_compound_list(&rtemp, lexer, vars) == PARSER_OK)
                {
                    new->pdo = rtemp;
                    token = lexer_peek(lexer);
                    if (token.type == TOKEN_DONE)

                    {
                        lexer_pop(lexer);
                        return PARSER_OK;
                    }
                }
            }
            free_until(new);
            free(*res);
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
