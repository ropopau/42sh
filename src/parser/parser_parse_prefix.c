#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    prefix = ASSIGNMENT_WORDS
        | redirection;

*/
int is_valid_name(char *str)
{
    char *cpy = str;

    // Si le debut n'est pas un _ ni alphabet
    if (*cpy != '_' && !(*cpy >= 'a' && *cpy <= 'z')
        && !(*cpy >= 'A' && *cpy <= 'Z'))
        return 0;
    cpy++;
    while (*cpy != '\0')
    {
        if (*cpy != '_' && !(*cpy >= 'a' && *cpy <= 'z')
            && !(*cpy >= 'A' && *cpy <= 'Z') && !(*cpy >= '0' && *cpy <= '9'))
            return 0;
        cpy++;
    }

    return 1;
}

int verifassign(char *str, struct varlist *varlist)
{
    char *temp = calloc(128, 1);
    int tempi = 0;
    while (str[tempi] != '\0')
    {
        temp[tempi] = str[tempi];
        tempi++;
    }

    char *cpy = temp;
    char *key = calloc(128, sizeof(char));
    int ind = 0;

    while (1)
    {
        if (*cpy == '\0')
        {
            free(temp);
            free(key);
            return 0;
        }
        if (*cpy == '=')
        {
            key[ind] = '\0';
            break;
        }
        key[ind] = *cpy;
        ind++;
        cpy++;
    }
    cpy++;
    if (is_valid_name(key))
    {
        char *value = calloc(128, 1);
        strcpy(value, cpy);
        free(temp);
        append_varlist(varlist, key, value);
        return 1;
    }

    free(temp);
    free(key);
    return 0;
}

enum parser_status parse_prefix(struct ast **res, struct lexer *lexer,
                                struct varlist *varlist)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS)
    {
        if (verifassign(token.value, varlist))
        {
            token.type = TOKEN_ASS_WORDS;
            lexer_pop(lexer);
            *res = ast_new(u_assign);
            return PARSER_OK;
        }
    }

    if (parse_redirection(res, lexer) == PARSER_OK)
    {
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
