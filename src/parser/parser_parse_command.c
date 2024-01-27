
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    command -> simple_command
             | shell command { redirection } ;

*/

enum parser_status parse_command(struct ast **res, struct lexer *lexer,
                                 struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_IF || token.type == TOKEN_WHILE
        || token.type == TOKEN_UNTIL)
        return parse_shell_command(res, lexer, vars);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_NEGA)
        return parse_simple_command(res, lexer, vars);
    return PARSER_UNEXPECTED_TOKEN;
}
