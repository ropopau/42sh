#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    redirection
    = [IONUMBER] ( '>' | '<' | '>>' | '>&' | '<&' | '>|' | '<>') WORD ;

*/

enum parser_status parse_redirection(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    struct token token2 = double_lexer_peek(lexer);
    if( token.type == TOKEN_REDIR && token2.type == TOKEN_WORDS)
    {
        token = lexer_peek(lexer);
        if (token.type == TOKEN_REDIR)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
            if (token.type == TOKEN_WORDS)
            {
                struct redir *redir = create_redir();
                *res = ast_new(u_redir);
                (*res)->cat.u_redir = redir;
                (*res)->type = u_redir;
                redir = redir_value(lexer, redir);
                lexer_pop(lexer);
                redir = redir_file(lexer, redir);
                return PARSER_OK;
            }
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
