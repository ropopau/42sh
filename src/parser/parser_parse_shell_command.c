#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*


        shell_command = rule_if
                      | rule_while
                      | rule_until
                      ;


*/

enum parser_status parse_shell_command(struct ast **res, struct lexer *lexer)
{
    if (parse_rule_if(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    if (parse_rule_while(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    if (parse_rule_until(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    if (parse_rule_for(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_ACC_O)
    {
        lexer_pop(lexer);
        if (parse_compound_list(res, lexer) == PARSER_OK)
        {
            token = lexer_peek(lexer);
            if (token.type == TOKEN_ACC_F)
            {
                lexer_pop(lexer);
                return PARSER_OK;
            }
            free_compound_list((*res)->cat.u_co_list);
            free(*res);
        }
    }
    if (token.type == TOKEN_PAR_O)
    {
        lexer_pop(lexer);
        if (parse_compound_list(res, lexer) == PARSER_OK)
        {
            token = lexer_peek(lexer);
            if (token.type == TOKEN_PAR_F)
            {
                (*res)->cat.u_co_list->is_subshell = 1;
                lexer_pop(lexer);
                return PARSER_OK;
            }
            free_compound_list((*res)->cat.u_co_list);
            free(*res);
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
