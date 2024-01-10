#include <stdio.h>
#include <stdlib.h>
#include "parser.h"


struct simple_command *create_simple_command(struct ast **res)
{
    struct simple_command *new = malloc(sizeof(struct simple_command));
    char **str = malloc(sizeof(char *));
    str[0] = NULL;
    new->taille = 1;
    new->args = str;
    return new;
}



void append_simple_command2(struct simple_command *res,struct lexer *lexer)
{
    realloc(res->args,res->taille + sizeof(char *));
    res->args[res->taille - 1] = lexer->current_tok.value;
    res->args[res->taille] = NULL;
    res->taille += 1;

}


/*
void append_simple_command(struct ast **res,struct lexer *lexer)
{
    realloc((*res)->cat,taille + sizeof(char *));
    (*res)->cat->args[taille - 1] = lexer->current_tok->value;
    (*res)->cat->args[taille] = NULL;
    (*res)->cat->taille += 1;

}
*/
enum parser_status parse(struct ast **res,struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if(token.type == TOKEN_EOF || token.type == TOKEN_BN)
    {
        return PARSER_OK;
    }
    if(parse_list(res,lexer) == PARSER_OK)
    {
        token = lexer_peek(lexer);
        if(token.type == TOKEN_EOF || token.type == TOKEN_BN)
        {
            return PARSER_OK;
        }
    }
    // free ?
    return PARSER_UNEXPECTED_TOKEN;
}


enum parser_status parse_list(struct ast **res,struct lexer *lexer)
{

    if(parse_simple_command(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_simple_command(struct ast **res,struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS)
    {
        lexer_pop(lexer);
        struct simple_command *new = create_simple_command(res);
        (*res)->cat.u_simple_com = new;
        (*res)->type = u_list;
        while(parse_element(res,lexer) == PARSER_OK)
        {
        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
enum parser_status parse_element(struct ast **res,struct lexer *lexer)
{

    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS)
    {
        append_simple_command2((*res)->cat.u_simple_com,lexer);
        lexer_pop(lexer);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

