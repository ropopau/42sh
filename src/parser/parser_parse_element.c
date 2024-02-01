#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    element  = WORD
             | redirection
             ;

*/

enum parser_status parse_element(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type != TOKEN_OP && token.type != TOKEN_PIPE
        && token.type != TOKEN_BN && token.type != TOKEN_PV
        && token.type != TOKEN_REDIR && token.type != TOKEN_EOF
        && token.type != TOKEN_ERROR && token.type != TOKEN_ASS_WORDS
        && token.type != TOKEN_PAR_O && token.type != TOKEN_PAR_F)
    {
        token = lexer_pop(lexer);
        append_simple_command((*res)->cat.u_simple_command, lexer);
        return PARSER_OK;
    }

    struct ast *temp = NULL;
    if (parse_redirection(&temp, lexer) == PARSER_OK)
    {
        append_list((*res)->cat.u_simple_command->redir_list, temp);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
