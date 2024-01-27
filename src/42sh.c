#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "eval/eval.h"
#include "lexer/lexer.h"
#include "misc/hash_map/hash_map.h"
#include "parser/parser.h"
#include "usage/usage.h"

int launch(int argc, char *argv[], FILE *ok, struct hash_map *vars)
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

/*  @ = ARGUMENTS SOUS FORME DE LISTE
 *  * = ARGUMENTS SOUS FORME DE STRING
 *  ? = DERNIER CODE DE SORTIE
 *  $ = ID DU PROCESS EN COURS
 *  1 .. n = neme arguments
 *  # = NOMBRE DARGUMENTS
 *  RANDOM = NOMBRE ALEATOIRE ENTRE 0 et 32767
 *  UID = USER ID DU PROCESS EM COURS
 *  OLDPWD = repertoire precedent
 *  PWD = repertoire actuel
 *  IFS = separateur
 */

int main(int argc, char *argv[])
{
    int ret = 0;
    struct hash_map *vars = hash_map_init(8);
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
