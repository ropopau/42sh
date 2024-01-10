#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "ast.h"
#include <string.h>


struct simple_command *create_simple_command(struct lexer *lexer)
{
    struct simple_command *new = malloc(sizeof(struct simple_command));
    char **str = malloc(sizeof(char *) * 2);
    char * temp = malloc(strlen(lexer->current_tok.value) + 1);
    strcpy(temp,lexer->current_tok.value);
    str[0] = temp;
    str[1] = NULL;
    new->taille = 2;
    new->args = str;
    return new;
}

struct u_list *create_u_list(struct lexer *lexer)
{
    struct u_list *new = malloc(sizeof(struct list));
    new->size = 0;
    new->node = NULL;
    return new;
}

void append_u_list(struct u_list *list, struct ast *new,struct lexer *lexer)
{
    if (!list->node)
    {
        list->node = new;
    }
    else
    {
        struct ast *tmp = list->node;
        while (tmp)
            tmp = tmp->next;
        tmp = new;
    }
    list->size++;
}


void append_simple_command(struct simple_command *res,struct lexer *lexer)
{
    res->args = realloc(res->args,res->taille * sizeof(char *) + sizeof(char *));
    char * temp = malloc(strlen(lexer->current_tok.value) + 1);
    strcpy(temp,lexer->current_tok.value);
    res->args[res->taille - 1] = temp;
    res->args[res->taille] = NULL;
    res->taille += 1;

}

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
    // free ?
    return PARSER_UNEXPECTED_TOKEN;
}

/*

    list    -> simple_command;

*/


enum parser_status parse_list(struct ast **res,struct lexer *lexer)
{

    if(parse_simple_command(res,lexer) == PARSER_OK)
    {
        struct simple_command *com = create_simple_command(lexer); // create simple_com
        (*res)->cat.u_simple_com = com;
        (*res)->type = u_simple_command;       // create node

        struct u_list *list = create_u_list(lexer); // create list

        append_u_list(list, res, lexer); // append simple_com into list
        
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
    if (token.type == TOKEN_WORDS)
    {
        token = lexer_pop(lexer);
        struct ast *temp = ast_new(u_simple_command);
        *res =temp;
        struct simple_command *new = create_simple_command(lexer);
        (*res)->cat.u_simple_com = new;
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
    if (token.type == TOKEN_WORDS)
    {
        token = lexer_pop(lexer);
        append_simple_command((*res)->cat.u_simple_com,lexer);
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}

