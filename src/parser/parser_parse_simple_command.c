#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    simple_command  = prefix { prefix }
                    | { prefix }WORD { element } ;

*/

enum parser_status parse_simple_command(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (parse_prefix(res, lexer) == PARSER_OK)
    {
        lexer_pop(lexer);
    }
    while (parse_prefix(res, lexer) == PARSER_OK)
    {
        lexer_pop(lexer);
    }
    if (token.type == TOKEN_WORDS || token.type == TOKEN_NEGA)
    {
        token = lexer_pop(lexer);
        struct ast *temp = ast_new(u_simple_command);
        *res = temp;
        struct simple_command *new = create_simple_command(lexer);
        (*res)->cat.u_simple_command = new;
        (*res)->type = u_simple_command;
        while (parse_element(res, lexer) == PARSER_OK)
        {}
        return PARSER_OK;
    }
    return PARSER_OK;
}
