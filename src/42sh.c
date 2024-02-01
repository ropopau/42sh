#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "eval/eval.h"
#include "lexer/lexer.h"
#include "misc/hash_map/hash_map.h"
#include "parser/parser.h"
#include "usage/usage.h"

static void free_launch(struct lexer *lexer, FILE *f, struct hash_map *vars)
{
    lexer_free(lexer);
    hash_map_func_free(vars->func);
    hash_map_free(vars);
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
        status = parse(&ast, lexer);
        if (status == PARSER_UNEXPECTED_TOKEN)
        {
            if (ast != NULL)
                free_ast(ast);
            return -777;
        }
    }
    if (ast != NULL)
    {
        ret = execute_ast(ast, vars);
        free_ast(ast);
    }
    return ret;
}

int launch(int argc, char *argv[], FILE *ok, struct hash_map *vars)
{
    FILE *f = NULL;
    if (ok == NULL)
        f = create_input(argc, argv, vars);
    else
        f = ok;
    if (f == NULL)
    {
        hash_map_func_free(vars->func);
        hash_map_free(vars);
        return 2;
    }
    struct lexer *lexer = lexer_new(f);
    if (lexer == NULL)
    {
        hash_map_func_free(vars->func);
        hash_map_free(vars);
        return 0;
    }
    struct ast *ast = NULL;
    enum parser_status status = parse(&ast, lexer);
    int ret = 0;
    if (status == PARSER_UNEXPECTED_TOKEN)
    {
        if (ast != NULL)
            free_ast(ast);
        free_launch(lexer, f, vars);
        return 2;
    }
    ret = get_command_lines(lexer, vars, ast, status);
    if (ret == 777)
    {
        free_launch(lexer, f, vars);
        return 2;
    }
    free_launch(lexer, f, vars);
    return ret;
}

static void copy_pwd(char *pwd, char *get_pwd)
{
    if ((get_pwd = getenv("PWD")) != NULL)
        strcpy(pwd, get_pwd);
    else
        pwd = getcwd(pwd, 128);
}

static void init_vars(struct hash_map *vars)
{
    char *interro_k = calloc(2, 1);
    char *interro_v = calloc(128, 1);
    char *dollar_k = calloc(2, 1);
    char *dollar_v = calloc(128, 1);
    char *uid_k = calloc(4, 1);
    char *uid_v = calloc(128, 1);
    char *pwd_k = calloc(4, 1);
    char *pwd_v = calloc(1024, 1);

    strcpy(interro_k, "?");
    strcpy(dollar_k, "$");
    strcpy(uid_k, "UID");
    strcpy(pwd_k, "PWD");
    my_itoa(getuid(), uid_v);
    my_itoa(getpid(), dollar_v);
    char *gg = NULL;
    copy_pwd(pwd_v, gg);

    bool updated;
    hash_map_insert(vars, interro_k, interro_v, &updated);
    hash_map_insert(vars, dollar_k, dollar_v, &updated);
    hash_map_insert(vars, uid_k, uid_v, &updated);
    hash_map_insert(vars, pwd_k, pwd_v, &updated);
}

int main(int argc, char *argv[])
{
    int ret = 0;
    struct hash_map *vars = hash_map_init(8);
    vars->func = hash_map_func_init(8);
    init_vars(vars);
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
            ret = launch(argc, argv, file, vars);
            //           free(buffer);
        }
        return 2;
    }
    else
    {
        ret = launch(argc, argv, NULL, vars);
    }
    return ret;
}
