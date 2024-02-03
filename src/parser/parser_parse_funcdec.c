

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

struct func *create_func(char *name, struct ast *body)
{
    struct func *new = malloc(sizeof(struct func));
    new->name = name;
    new->body = body;
    new->is_subshell = 0;
    return new;
}

int check_valid_name(char *name)
{
    if (name == NULL)
        return 0;
    if (strcmp(name, "echo") == 0)
        return 0;
    if (strcmp(name, "true") == 0)
        return 0;
    if (strcmp(name, "false") == 0)
        return 0;
    if (strcmp(name, "cd") == 0)
        return 0;
    if (strcmp(name, ".") == 0)
        return 0;
    if (strcmp(name, "exit") == 0)
        return 0;
    if (strcmp(name, "export") == 0)
        return 0;
    if (strcmp(name, "unset") == 0)
        return 0;
    if (strlen(name) > 1 && isdigit(name[0]) != 0)
        return 0;
    return 1;
}

enum parser_status parse_funcdec(struct ast **res, struct lexer *lexer)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_WORDS)
    {
        char *name = malloc(sizeof(char) * strlen(token.value) + sizeof(char));
        strcpy(name, token.value);
        if (check_valid_name(name) == 0)
        {
            fprintf(stderr, "42: %s Not a valid name\n", name);
            free(name);
            return PARSER_UNEXPECTED_TOKEN;
        }
        lexer_pop(lexer);
        token = lexer_peek(lexer);
        if (token.type == TOKEN_PAR_O)
        {
            lexer_pop(lexer);
            token = lexer_peek(lexer);
            if (token.type == TOKEN_PAR_F)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
                while (token.type == TOKEN_BN)
                {
                    lexer_pop(lexer);
                    token = lexer_peek(lexer);
                }
                struct ast *body = NULL;
                if (parse_shell_command(&body, lexer) == PARSER_OK)
                {
                    *res = ast_new(u_func);
                    struct func *new = create_func(name, body);
                    (*res)->cat.u_func = new;

                    return PARSER_OK;
                }
            }
        }
        free(name);
    }
    return PARSER_UNEXPECTED_TOKEN;
}
