#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

void free_redir(struct redir *redir)
{
    free(redir->file);
    free(redir->value);
    free(redir);
}

struct redir *create_redir(void)
{
    struct redir *new = malloc(sizeof(struct redir));
    return new;
}
enum parser_status parse_redirection(struct ast **res, struct lexer *lexer)
{
    int ionumber = -1;
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS
        && (atoi(token.value) != 0 || strcmp(token.value, "0") == 0))
    {
        ionumber = atoi(token.value);
        lexer_pop(lexer);
    }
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
            (*res)->cat.u_redir->ionumber = ionumber;
            char *value =
                malloc(strlen(lexer->current_tok.value) * sizeof(char) + 1);
            strcpy(value, lexer->current_tok.value);
            (*res)->cat.u_redir->value = value;
            lexer_pop(lexer);
            char *file =
                malloc(strlen(lexer->current_tok.value) * sizeof(char) + 1);
            strcpy(file, lexer->current_tok.value);
            (*res)->cat.u_redir->file = file;
            return PARSER_OK;
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
