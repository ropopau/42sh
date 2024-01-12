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

    list    -> and_or { ';' and_or } [ ';' ] ;

*/

enum parser_status parse_list(struct ast **res,struct lexer *lexer)
{
    struct ast *ltemp = NULL;

    if(parse_and_or(&ltemp,lexer) == PARSER_OK)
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
            if(parse_and_or(&rtemp,lexer) == PARSER_OK)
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

    and_or -> pipeline;

*/

enum parser_status parse_and_or(struct ast **res,struct lexer *lexer)
{
    if (parse_pipeline(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

/*

    pipeline -> command;

*/

enum parser_status parse_pipeline(struct ast ** res, struct lexer *lexer)
{
    if (parse_command(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

/*

    command -> simple_command
             | shell command ;

*/

enum parser_status parse_command(struct ast ** res, struct lexer *lexer)
{
    if (parse_simple_command(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    if (parse_shell_command(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_shell_command(struct ast ** res, struct lexer *lexer)
{
    if (parse_rule_if(res,lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_rule_if(struct ast ** res, struct lexer *lexer)
{

    struct ast *ltemp = NULL;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_IF)
    {

        lexer_pop(lexer);
        if (parse_compound_list(&ltemp,lexer) == PARSER_OK)
        {

            *res = ast_new(u_if);
            struct pif *new = create_if();
            new->cond = ltemp;
            (*res)->cat.u_if = new;
            (*res)->type = u_if;
            token = lexer_peek(lexer);
            if (token.type == TOKEN_THEN)
            {
                lexer_pop(lexer);
                struct ast *rtemp = NULL;
                if (parse_compound_list(&rtemp,lexer) == PARSER_OK)
                {

                    new->then = rtemp;
                    struct ast * etemp = NULL;
                    if(parse_else_clause(&etemp,lexer) == PARSER_OK)
                    {
                        new->elif = etemp;
                    }
                    token = lexer_peek(lexer);
                    if (token.type == TOKEN_FI)
                    {
                        lexer_pop(lexer);
                        return PARSER_OK;
                    }
                }

            }

        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}


enum parser_status parse_else_clause(struct ast ** res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if(token.type == TOKEN_ELSE)
    {
        lexer_pop(lexer);

        if(parse_compound_list(res,lexer) == PARSER_OK)
        {
            return PARSER_OK;
        }
    }
    else if (token.type == TOKEN_ELIF)
    {
        lexer_pop(lexer);
        struct ast *ltemp = NULL;
        if(parse_compound_list(&ltemp,lexer) == PARSER_OK)
        {
            *res = ast_new(u_if);
            struct pif *new = create_if();
            new->cond = ltemp;
            (*res)->cat.u_if = new;
            (*res)->type = u_if;
            token = lexer_peek(lexer);
            if (token.type == TOKEN_THEN)
            {
                lexer_pop(lexer);
                struct ast *rtemp = NULL;
                if (parse_compound_list(&rtemp,lexer) == PARSER_OK)
                {

                    new->then = rtemp;
                    struct ast * etemp = NULL;
                    if(parse_else_clause(&etemp,lexer) == PARSER_OK)
                    {
                        new->elif = etemp;
                    }
                    return PARSER_OK;
                }
            }
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}

enum parser_status parse_compound_list(struct ast ** res, struct lexer *lexer)
{


        struct token token = lexer_peek(lexer);
        while( token.type == TOKEN_BN)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
        }

        struct ast * ltemp = NULL;
        if (parse_and_or(&ltemp,lexer) == PARSER_OK)
        {

            *res = ast_new(u_co_list);
            struct co_list *new = create_co_list();
            (*res)->cat.u_co_list = new;
            (*res)->type = u_co_list;
            co_append_list(new,ltemp);

            token = lexer_peek(lexer);
            while(token.type == TOKEN_PV || token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
                while(token.type == TOKEN_BN)
                {
                    lexer_pop(lexer);
                    token = lexer_peek(lexer);
                }
                struct ast * rtemp = NULL;
                if(parse_and_or(&rtemp,lexer) == PARSER_OK)
                {

                    co_append_list(new,rtemp);

                }
                else
                    return PARSER_OK;
            }
            token = lexer_peek(lexer);
            if(token.type == TOKEN_PV)
            {
                lexer_pop(lexer);
            }
            token = lexer_peek(lexer);
            while(token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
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

