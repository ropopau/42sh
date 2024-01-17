#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    element  -> WORD ;

*/

enum parser_status parse_element(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_APO)
    {
        token = lexer_pop(lexer);
        append_simple_command((*res)->cat.u_simple_command, lexer);
        return PARSER_OK;
    }
    if (parse_redirections(res, lexer) == PARSER_OK){
         return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
