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


void print_error(struct token token)
{
  if(token.type == TOKEN_PV)
  {
    fprintf(stderr,"42sh: Unexpected token ';' \n");
  }
  else if(token.type == TOKEN_IF)
  {
    fprintf(stderr,"42sh: Unexpected IF \n");
  }
  else if(token.type == TOKEN_EOF)
  {
    fprintf(stderr,"42sh: Unexpected EOF \n");
  }
  else if(token.type == TOKEN_FI)
  {
    fprintf(stderr,"42sh: Unexpected FI \n");
  }
  else if(token.type == TOKEN_NEGA)
  {
    fprintf(stderr,"42sh: Unexpected ! \n");
  }
}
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
    token = lexer_peek(lexer);
    print_error(token);   
    return PARSER_UNEXPECTED_TOKEN;
}
