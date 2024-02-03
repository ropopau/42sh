#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"

void print_error(struct token token);

/*
    input   -> list '\n'
            |  list EOF
            |  '\n'
            | EOF
            ;
*/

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
        fprintf(stderr, "42sh: error while parsing\n");
    }
    token = lexer_peek(lexer);
    print_error(token);
    return PARSER_UNEXPECTED_TOKEN;
}

static void print_sec_error(struct token token)
{
    if (token.type == TOKEN_WHILE)
        fprintf(stderr, "42sh: Unexpected 'WHILE' \n");
    else if (token.type == TOKEN_UNTIL)
        fprintf(stderr, "42sh: Unexpected 'UNTIL' \n");
    else if (token.type == TOKEN_DONE)
        fprintf(stderr, "42sh: Unexpected 'DONE' \n");
    else if (token.type == TOKEN_DO)
        fprintf(stderr, "42sh: Unexpected 'DO' \n");
    else if (token.type == TOKEN_REDIR)
        fprintf(stderr, "42sh: Unexpected redirection \n");
    else if (token.type == TOKEN_ACC_O)
        fprintf(stderr, "42sh: Unexpected '{' \n");
    else if (token.type == TOKEN_ACC_F)
        fprintf(stderr, "42sh: Unexpected '}' \n");
    else if (token.type == TOKEN_PAR_O)
        fprintf(stderr, "42sh: Unexpected '(' \n");
    else if (token.type == TOKEN_PAR_F)
        fprintf(stderr, "42sh: Unexpected ')' \n");
    else if (token.type == TOKEN_WORDS)
        fprintf(stderr, "42sh: Unexpected '%s' \n", token.value);
}

void print_error(struct token token)
{
    if (token.type == TOKEN_PV)
        fprintf(stderr, "42sh: Unexpected token ';' \n");
    else if (token.type == TOKEN_IF)
        fprintf(stderr, "42sh: Unexpected 'IF' \n");
    else if (token.type == TOKEN_THEN)
        fprintf(stderr, "42sh: Unexpected 'THEN' \n");
    else if (token.type == TOKEN_ELSE)
        fprintf(stderr, "42sh: Unexpected 'ELSE' \n");
    else if (token.type == TOKEN_ELIF)
        fprintf(stderr, "42sh: Unexpected 'ELIF' \n");
    else if (token.type == TOKEN_EOF)
        fprintf(stderr, "42sh: Unexpected EOF \n");
    else if (token.type == TOKEN_FI)
        fprintf(stderr, "42sh: Unexpected 'FI' \n");
    else if (token.type == TOKEN_NEGA)
        fprintf(stderr, "42sh: Unexpected '!' \n");
    else if (token.type == TOKEN_OP)
        fprintf(stderr, "42sh: Unexpected '&&' or '||' \n");
    else if (token.type == TOKEN_PIPE)
        fprintf(stderr, "42sh: Unexpected '|' \n");
    else
        print_sec_error(token);
}
