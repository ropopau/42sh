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
    return PARSER_UNEXPECTED_TOKEN;
}
