#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

// Alexis veut le deplacer donc je marque

struct redir *get_redir(int ionb, struct lexer *lexer){
    struct redir *new = malloc(sizeof(struct redir));
    new->nb = ionb;
    if (strcmp(lexer->current_tok.value, ">") == 0){
        new->type = simple_right;
    }
    else if (strcmp(lexer->current_tok.value, "<") == 0){
        new->type = simple_left;
    }
    else if (strcmp(lexer->current_tok.value, ">>") == 0){
        new->type = double_right;
    }
    else if (strcmp(lexer->current_tok.value, ">&") == 0){
        new->type = right_esper;
    }
    else if (strcmp(lexer->current_tok.value, "<&") == 0){
        new->type = left_esper;
    }
    else if (strcmp(lexer->current_tok.value, ">|") == 0){
        new->type = right_pipe;
    }
    else if (strcmp(lexer->current_tok.value, "<>") == 0){
        new->type = both;
    }
    return new;
}

enum parser_status parse_redirections(struct ast **res, struct lexer *lexer)
{
    int ionb = 1;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS 
            && (atoi(token.value) != 0 || strcmp(token.value,"0") == 0))
    {
        lexer_pop(lexer);

        ionb = atoi(lexer->current_tok.value);
    }
    token = lexer_peek(lexer);
    if(token.type == TOKEN_REDIR)
    {
        lexer_pop(lexer);
        token = lexer_peek(lexer);
        if(token.type == TOKEN_WORDS)
        {
            struct redir *new = get_redir(ionb, lexer);
            *res = ast_new(u_redir);
            (*res)->cat.u_redir = new;
            (*res)->type = u_redir;
            lexer_pop(lexer);
            return PARSER_OK;
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
