#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "ast.h"
#include <string.h>

/*
    input   -> list '\n'
            |  list EOF
            |  '\n'
            | EOF
            ;
*/

enum parser_status parse(struct ast **res,struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if(token.type == TOKEN_EOF || token.type == TOKEN_BN)
    {
        lexer_pop(lexer);
        return PARSER_OK;
    }
    if(parse_list(res,lexer) == PARSER_OK) 
    {
        token = lexer_peek(lexer);
        if(token.type == TOKEN_EOF || token.type == TOKEN_BN) 
        {
            lexer_pop(lexer);
            return PARSER_OK;
        }
    }
    if(token.type == TOKEN_ERROR)
    {
        fprintf(stderr,"%s",token.value);
    }
    return PARSER_UNEXPECTED_TOKEN;
}

/*

    list    -> simple_command;

*/

enum parser_status parse_list(struct ast **res,struct lexer *lexer)
{
    struct ast *ltemp = NULL;

    if(parse_simple_command(&ltemp,lexer) == PARSER_OK)
    {
        *res = ast_new(u_list);
        struct list *list = create_list(); // create list
        (*res)->cat.u_list = list;
        (*res)->type = u_list;
        append_list(list,ltemp);
        struct token token = lexer_peek(lexer);
        while(token.type == TOKEN_PV)
        {
            lexer_pop(lexer);
            struct ast *rtemp = NULL;
            if(parse_simple_command(&rtemp,lexer) == PARSER_OK)
            {
                append_list(list,rtemp);
            }
            token = lexer_peek(lexer);

        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

/*

    simple_command  -> WORD { element } ;

*/




enum parser_status parse_simple_command(struct ast **res,struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_APO)
    {
        token = lexer_pop(lexer);
        struct ast *temp = ast_new(u_simple_command);
        *res =temp;
        struct simple_command *new = create_simple_command(lexer);
        (*res)->cat.u_simple_command = new;
        (*res)->type = u_simple_command;
        while(parse_element(res,lexer)== PARSER_OK)
        {

        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}


/*

    element  -> WORD ;

*/


enum parser_status parse_element(struct ast **res,struct lexer *lexer)
{

    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS || token.type == TOKEN_APO)
    {
        token = lexer_pop(lexer);
        append_simple_command((*res)->cat.u_simple_command,lexer);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_command(struct ast **res,struct lexer *lexer)
{

    if (parse_simple_command(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_pipeline(struct ast **res,struct lexer *lexer)
{

    if (parse_command(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_and_or(struct ast **res,struct lexer *lexer)
{

    if (parse_pipeline(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
