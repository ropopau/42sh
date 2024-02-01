
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    command -> simple_command
             | shell command { redirection } ;

*/

enum parser_status parse_command(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    struct token token2 = double_lexer_peek(lexer);
    if (token.type == TOKEN_WORDS && token2.type == TOKEN_PAR_O)
    {
        if (parse_funcdec(res, lexer) == PARSER_OK)
        {
            return PARSER_OK;
        }
    }
    if (token.type == TOKEN_IF || token.type == TOKEN_WHILE
        || token.type == TOKEN_UNTIL || token.type == TOKEN_ACC_O
        || token.type == TOKEN_FOR || token.type == TOKEN_PAR_O)
    {
        if (parse_shell_command(res, lexer) == PARSER_OK)
        {
            struct ast *temp_redir = NULL;
            while (parse_redirection(&temp_redir, lexer) == PARSER_OK)
            {
                if ((*res)->type == u_if)
                {
                    append_list((*res)->cat.u_if->redir_list, temp_redir);
                }
                else if ((*res)->type == u_while)
                {
                    append_list((*res)->cat.u_while->redir_list, temp_redir);
                }
                else if ((*res)->type == u_until)
                {
                    append_list((*res)->cat.u_until->redir_list, temp_redir);
                }
                else if ((*res)->type == u_co_list)
                {
                    append_list((*res)->cat.u_co_list->redir_list, temp_redir);
                }
                temp_redir = NULL;
            }
            return PARSER_OK;
        }
    }
    else if (token.type == TOKEN_WORDS || token.type == TOKEN_NEGA
             || token.type == TOKEN_REDIR)
        return parse_simple_command(res, lexer);
    return PARSER_UNEXPECTED_TOKEN;
}
