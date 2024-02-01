
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"


void free_var_and_redir(struct var_and_redir *a)
{

    free_list(a->redir_list);
    free_varlist(a->varlist, 1);
    free(a);
}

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

struct redir *redir_value(struct lexer *lexer, struct redir *redir)
{
    size_t nmb_digit = 0;
    while (nmb_digit < strlen(lexer->current_tok.value)
           && isdigit(lexer->current_tok.value[nmb_digit]) != 0)
    {
        nmb_digit++;
    }
    char *value = malloc((strlen(lexer->current_tok.value) - nmb_digit)
                         * (sizeof(char) + 1));
    strncpy(value, &lexer->current_tok.value[nmb_digit],
            strlen(lexer->current_tok.value) - nmb_digit + 1);
    redir->value = value;
    if (nmb_digit != 0)
    {
        char *value_io = malloc(nmb_digit * (sizeof(char) + 1));
        strncpy(value_io, lexer->current_tok.value, nmb_digit);
        int ion = atoi(value_io);
        redir->ionumber = ion;
        free(value_io);
    }
    else
    {
        if (strcmp(redir->value, ">") == 0)
            redir->ionumber = 1;
        else if (strcmp(redir->value, ">>") == 0)
            redir->ionumber = 1;
        else if (strcmp(redir->value, ">|") == 0)
            redir->ionumber = 1;
        else if (strcmp(redir->value, ">|") == 0)
            redir->ionumber = 1;
        else if (strcmp(redir->value, "<") == 0)
            redir->ionumber = 0;
        else if (strcmp(redir->value, "<&") == 0)
            redir->ionumber = 0;
        else if (strcmp(redir->value, ">&") == 0)
            redir->ionumber = 1;
        else if (strcmp(redir->value, ">&") == 0)
            redir->ionumber = 0;
    }
    return redir;
}

struct redir *redir_file(struct lexer *lexer, struct redir *redir)
{
    char *file = malloc(strlen(lexer->current_tok.value) * sizeof(char) + 1);
    strcpy(file, lexer->current_tok.value);
    redir->file = file;
    return redir;
}
