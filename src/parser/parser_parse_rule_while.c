#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

enum parser_status parse_rule_while(struct ast **res, struct lexer *lexer,
                                    struct hash_map *vars)
{
    struct ast *ltemp = NULL;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WHILE)
    {
        lexer_pop(lexer);
        if (parse_compound_list(&ltemp, lexer, vars) == PARSER_OK)
        {
            *res = ast_new(u_while);
            struct pwhile *new = create_while();
            new->cond = ltemp;
            (*res)->cat.u_while = new;
            (*res)->type = u_while;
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
            free_while(new);
            free(*res);
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
