#include "dot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int launch2(int argc, char *argv[], FILE *ok, struct hash_map *vars)
{
    FILE *f = NULL;
    if (ok == NULL)
        f = create_input(argc, argv);
    else
        f = ok;
    if (f == NULL)
    {
        hash_map_free(vars);
        return 2;
    }
    struct lexer *lexer = lexer_new(f);
    if (lexer == NULL)
    {
        hash_map_free(vars);
        return 0;
    }
    struct ast *ast = NULL;
    enum parser_status status = parse(&ast, lexer, vars);
    int ret = 0;
    if (status == PARSER_UNEXPECTED_TOKEN)
    {
        if (ast != NULL)
            free_ast(ast);
        lexer_free(lexer);
        fclose(f);
        hash_map_free(vars);
        return 2;
    }
    while (lexer->current_tok.type != TOKEN_EOF)
    {
        if (ast != NULL)
        {
            ret = execute_ast(ast, vars);
            free_ast(ast);
        }
        ast = NULL;
        status = parse(&ast, lexer, vars);
        if (status == PARSER_UNEXPECTED_TOKEN)
        {
            if (ast != NULL)
                free_ast(ast);
            hash_map_free(vars);
            lexer_free(lexer);
            fclose(f);
            return 2;
        }
    }

    if (ast != NULL)
    {
        ret = execute_ast(ast, vars);
        free_ast(ast);
    }
    lexer_free(lexer);
    hash_map_free(vars);
    fclose(f);
    return ret;
}

int dot(char *file, struct hash_map *vars)
{
    if (!file)
        errx(1,
             "42sh: filename argument required\n42sh: usage: . filename "
             "[arguments]\n");
    char *str[2];
    str[1] = file;
    return launch2(2, str, NULL, vars);
}
