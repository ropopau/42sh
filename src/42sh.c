#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "eval/eval.h"
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "usage/usage.h"

int launch(int argc, char *argv[], FILE *ok)
{
    FILE *f = NULL;
    if (ok == NULL)
        f = create_input(argc, argv);
    else
        f = ok;
    if (f == NULL)
        return 2;

    struct lexer *lexer = lexer_new(f);
    if (lexer == NULL)
    {
        return 0;
    }
    struct ast *ast = NULL;
    enum parser_status status = parse(&ast, lexer);
    int ret = 0;
    if (status == PARSER_UNEXPECTED_TOKEN)
    {
        if (ast != NULL)
            free_ast(ast);
        lexer_free(lexer);
        fclose(f);
        return 2;
    }
    while (lexer->current_tok.type != TOKEN_EOF)
    {
        if (ast != NULL)
        {
            ret = execute_ast(ast);
            free_ast(ast);
        }
        ast = NULL;
        status = parse(&ast, lexer);
        if (status == PARSER_UNEXPECTED_TOKEN)
        {
            if (ast != NULL)
                free_ast(ast);
            lexer_free(lexer);
            fclose(f);
            return 2;
        }
    }

    if (ast != NULL)
    {
        ret = execute_ast(ast);
        free_ast(ast);
    }
    lexer_free(lexer);
    fclose(f);
    return ret;
}

int main(int argc, char *argv[])
{
    int ret = 0;
    if (argc == 1 && isatty(STDIN_FILENO) == 1)
    {
        while (1)
        {
            char buffer[1024];
            printf("42sh$ ");
            char *resu = fgets(buffer, 1024, stdin);
            if (resu == NULL)
            {
                //             free(buffer);
                break;
            }
            if (strcmp(buffer, "\n") == 0)
                continue;

            buffer[strlen(resu)] = '\0';

            FILE *file = fmemopen(buffer, strlen(buffer) + 1, "r");
            ret = launch(argc, argv, file);
            //           free(buffer);
        }
        return 2;
    }
    else
    {
        ret = launch(argc, argv, NULL);
    }
    return ret;
}
