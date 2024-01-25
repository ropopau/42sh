#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"


/*

    prefix = redirection;

*/


enum parser_status parse_prefix(struct ast **res, struct lexer *lexer)
{
    if (parse_redirection(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
