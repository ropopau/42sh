#include "dot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static void free_launch(struct lexer *lexer, FILE *f)
{
    lexer_free(lexer);
    fclose(f);
}

static int get_command_lines(struct lexer *lexer, struct hash_map *vars,
                             struct ast *ast, int status)
{
    int ret = 0;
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
            return -777;
        }
    }
    return ret;
}

static int launch2(int argc, char *argv[], FILE *ok, struct hash_map *vars)
{
    FILE *f = NULL;
    if (ok == NULL)
        f = create_input(argc, argv, vars);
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
        free_launch(lexer, f);
        return 2;
    }
    ret = get_command_lines(lexer, vars, ast, status);
    if (ret == 777)
    {
        free_launch(lexer, f);
        return 2;
    }
    if (ast != NULL)
    {
        ret = execute_ast(ast, vars);
        free_ast(ast);
    }
    free_launch(lexer, f);
    return ret;
}

int dot(char *file, struct hash_map *vars)
{
    FILE *f;
    if ((f = fopen(file, "r")) == NULL) // File not correct
        errx(1,
             "42sh: filename argument required\n42sh: usage: . filename "
             "[arguments]\n");
    fseek(f, 0L, SEEK_END);
    long len_file = ftell(f);
    fclose(f);
    if (!len_file) // Verify if the file is not empty
        return 0;
    char *str[2];
    str[1] = file;
    return launch2(2, str, NULL, vars);
}
