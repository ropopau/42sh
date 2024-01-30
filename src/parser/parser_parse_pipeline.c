#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    pipeline = [ '!' ] command { '|' {'\n'}  command } ;

*/

enum parser_status parse_pipeline(struct ast **res, struct lexer *lexer,
                                  struct hash_map *vars)
{
    struct ast *ltemp = NULL;
    struct ast *nega = NULL;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_NEGA)
    {
        lexer_pop(lexer);
        nega = ast_new(u_nega);
    }
    token = lexer_peek(lexer);
    if (parse_command(&ltemp, lexer, vars) == PARSER_OK)
    {
        *res = ast_new(u_pipe);
        struct list *new = create_list();
        if (nega != NULL && token.type != TOKEN_NEGA)
        {
            new->neg = nega;
        }
        else if (nega != NULL)
        {
            free(nega);
        }
        (*res)->cat.u_pipe = new;
        (*res)->type = u_pipe;
        append_list(new, ltemp);
        token = lexer_peek(lexer);
        while (token.type == TOKEN_PIPE)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
            while (token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
            }
            struct ast *rtemp = NULL;
            if (parse_command(&rtemp, lexer, vars) == PARSER_OK)
            {
                append_list(new, rtemp);
                token = lexer_peek(lexer);
            }
            else
            {
                free_list(new);
                free(*res);
                return PARSER_UNEXPECTED_TOKEN;
            }
        }
        return PARSER_OK;
    }
    if (nega != NULL)
    {
        free(nega);
    }
    return PARSER_UNEXPECTED_TOKEN;
}
