#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"


/*

    pipeline -> command;

*/

enum parser_status parse_pipeline(struct ast **res, struct lexer *lexer)
{
    if (parse_command(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

