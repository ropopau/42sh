#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"

/*
    input   -> list '\n'
            |  list EOF
            |  '\n'
            | EOF
            ;
*/

enum parser_status parse(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_EOF || token.type == TOKEN_BN)
    {
        lexer_pop(lexer);
        return PARSER_OK;
    }
    if (parse_list(res, lexer) == PARSER_OK)
    {
        token = lexer_peek(lexer);
        if (token.type == TOKEN_EOF || token.type == TOKEN_BN)
        {
            lexer_pop(lexer);
            return PARSER_OK;
        }
    }
    if (token.type == TOKEN_ERROR)
    {
        fprintf(stderr, "%s", token.value);
    }
    return PARSER_UNEXPECTED_TOKEN;
}
