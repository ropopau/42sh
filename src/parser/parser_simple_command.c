#include <stdlib.h>
#include <string.h>

#include "parser.h"

void free_simple_command(struct simple_command *res)
{
    int i = 0;
    while (res->args[i] != NULL)
    {
        free(res->args[i]);
        i += 1;
    }
    free_list(res->redir_list);
    if (res->varlist != NULL)
        free_varlist(res->varlist, 0);

    free(res->args);
    free(res);
}
void append_simple_command(struct simple_command *res, struct lexer *lexer)
{
    res->args =
        realloc(res->args, res->taille * sizeof(char *) + sizeof(char *));
    char *temp = malloc(strlen(lexer->current_tok.value) + 1);
    strcpy(temp, lexer->current_tok.value);
    res->args[res->taille - 1] = temp;
    res->args[res->taille] = NULL;
    res->taille += 1;
}

struct simple_command *create_simple_command(struct lexer *lexer)
{
    struct simple_command *new = malloc(sizeof(struct simple_command));
    char **str = malloc(sizeof(char *) * 2);
    char *temp = malloc(128);

    strcpy(temp, lexer->current_tok.value);
    str[0] = temp;
    str[1] = NULL;
    new->taille = 2;
    new->args = str;
    new->varlist = NULL;
    new->redir_list = create_list();

    return new;
}
