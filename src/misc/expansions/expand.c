#define _POSIX_C_SOURCE 200809L
#include "expand.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../../eval/eval.h"
#include "../../parser/parser.h"

static void free_launch(struct lexer *lexer, FILE *f, struct hash_map *vars)
{
    lexer_free(lexer);
    //    hash_map_func_free(vars->func);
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

static int launch3(FILE *f, struct hash_map *vars)
{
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

static int get_varname_normal(char *varname, char *oldstr)
{
    // Si la variable commence mal,
    int cpt = 0;
    if (!(*oldstr >= 'a' && *oldstr <= 'z')
        && !(*oldstr >= 'A' && *oldstr <= 'Z')
        && !(*oldstr >= '0' && *oldstr <= '9') && *oldstr != '_'
        && *oldstr != '@' && *oldstr != '*' && *oldstr != '?' && *oldstr != '$'
        && *oldstr != '#')
        return 0;

    *varname = *oldstr;
    varname += 1;
    oldstr++;
    cpt++;
    // Tant que la lettre correspond avec un nom de variable
    while ((*oldstr >= 'a' && *oldstr <= 'z')
           || (*oldstr >= 'A' && *oldstr <= 'Z')
           || (*oldstr >= '0' && *oldstr <= '9') || *oldstr == '_')
    {
        *varname = *oldstr;
        varname += 1;
        oldstr++;
        cpt++;
    }
    return cpt;
}

static int get_varname_bracket(char *varname, char *oldstr)
{
    // Si la variable commence mal,
    int cpt = 0;
    oldstr++;
    cpt++;
    if (!(*oldstr >= 'a' && *oldstr <= 'z')
        && !(*oldstr >= 'A' && *oldstr <= 'Z')
        && !(*oldstr >= '0' && *oldstr <= '9') && *oldstr != '_'
        && *oldstr != '@' && *oldstr != '*' && *oldstr != '?' && *oldstr != '$'
        && *oldstr != '#')
        return -1;

    *varname = *oldstr;
    varname += 1;
    oldstr++;
    cpt++;
    // Tant que la lettre correspond avec un nom de variable
    while ((*oldstr >= 'a' && *oldstr <= 'z')
           || (*oldstr >= 'A' && *oldstr <= 'Z')
           || (*oldstr >= '0' && *oldstr <= '9') || *oldstr == '_')
    {
        *varname = *oldstr;
        varname += 1;
        oldstr++;
        cpt++;
    }

    if (*oldstr != '}')
        return -1;
    oldstr++;
    cpt++;
    return cpt;
}

static int get_varname_com_sub_par(char *varname,
                               char *oldstr) //, struct hash_map *hash)
{
    // Si la variable commence mal,
    int cpt = 0;
    oldstr++;
    cpt++;
    int nb_subpar = 1;
    while (1)
    {
        if (*oldstr == '\\'){
            *varname = *oldstr;
            *(varname + 1)= *(oldstr + 1);
            varname += 2;
            oldstr += 2;
            cpt += 2;
        }
        if (*oldstr == '\n' || *oldstr == '\0')
            return -1;
        if (*oldstr == '(')
            nb_subpar++;

        if (*oldstr == ')'){
            if (nb_subpar == 0)
                return -1;
            nb_subpar--;
            if (nb_subpar == 0)
                break;
        }
        *varname = *oldstr;
        varname += 1;
        oldstr++;
        cpt++;
    }
    if (!(nb_subpar == 0))
        return -1;
    oldstr++;
    cpt++;
    return cpt;
}
static int get_varname_com_sub_bq(char *varname,
                               char *oldstr) //, struct hash_map *hash)
{
    // Si la variable commence mal,
    int cpt = 0;
    oldstr++;
    cpt++;

    while (*oldstr != '`')
    {
        if (*oldstr == '\n' || *oldstr == '\0')
            return -1; 
        if (*oldstr == '\\'){
            *varname = *oldstr;
            *(varname + 1)= *(oldstr + 1);
            varname += 2;
            oldstr += 2;
            cpt += 2;
        }
        *varname = *oldstr;
        varname += 1;
        oldstr++;
        cpt++;
    }

    oldstr++;
    cpt++;
    return cpt;
}

static char *expand_command(char **oldstr, struct hash_map *vars, char actu)
{
    char *varname = calloc(128, 1);
    char *command = calloc(128, 1);
    int res = -1;
    if (actu == '(')
        res = get_varname_com_sub_par(command, *oldstr); //, vars);
    else
        res = get_varname_com_sub_bq(command, *oldstr); //, vars);

    // Fichier contenant la commande
    
    if (res == -1)
    {
        free(command);
        varname[0] = '$';
        return varname;
    }
    FILE *file = fmemopen(command, strlen(command) + 1, "r");
    int pipeline[2];
    int temp = dup(STDOUT_FILENO);

    if (pipe(pipeline) != 0)
        exit(2);

    dup2(pipeline[1], STDOUT_FILENO);
    close(pipeline[1]);
    struct hash_map *sub_vars = hash_map_dup(vars);
    launch3(file, sub_vars);
    fflush(stdout);

    fcntl(pipeline[0], F_SETFL, O_NONBLOCK);
    ssize_t nb = read(pipeline[0], varname, 128);
    if (nb > 0)
        varname[nb - 1] = '\0';

    dup2(temp, STDOUT_FILENO);

    free(command);
    *oldstr += res;
    return varname;
}

// Recupere le nom de la valeur
static int get_varname(char *varname, char *oldstr)
{
    int cpt = 0;
    if (*oldstr == '{')
        cpt += get_varname_bracket(varname, oldstr);
    else
        cpt += get_varname_normal(varname, oldstr);

    return cpt;
}

static int verif_spe(char **oldstr, char *varname, struct hash_map *vars,
                     int jmp)
{
    if (strcmp(varname, "RANDOM") == 0)
    {
        srand(time(NULL));
        my_itoa(rand() % 32767, varname);
        *oldstr += jmp;
        return 1;
    }
    int is_star = strcmp(varname, "*");
    int is_aro = strcmp(varname, "@");
    if (is_aro == 0)
    {
        varname[0] = '\0';
        *oldstr += 1;
        return 3;
    }
    if (is_star == 0)
    {
        varname[0] = '\0';
        int i = 0;
        char nb_ar[64];
        for (int j = 0; j < 64; j++)
        {
            nb_ar[j] = '\0';
        }
        my_itoa(i, nb_ar);

        char *actu = hash_map_get(vars, nb_ar);
        if (actu == NULL)
        {
            *oldstr += 1;
            return 2;
        }
        strcat(varname, actu);
        i++;
        my_itoa(i, nb_ar);
        actu = hash_map_get(vars, nb_ar);

        while (actu != NULL)
        {
            strcat(varname, " ");
            strcat(varname, actu);
            i++;
            my_itoa(i, nb_ar);
            actu = hash_map_get(vars, nb_ar);
        }
        *oldstr += 1;
        return 2;
    }

    return 0;
}

char *expand_var(char **oldstr, struct hash_map *vars)
{
    char *varname = calloc(128, 1);
    int jmp = get_varname(varname, *oldstr);

    int res_v = verif_spe(oldstr, varname, vars, jmp);
    if (res_v == 1 || res_v == 2 || res_v == 3)
    {
        return varname;
    }

    if (jmp == -1)
    {
        free(varname);
        fprintf(stderr, "expand: unexpected EOF\n");
        exit(2);
    }
    if (jmp == 0)
    {
        varname[0] = '$';
        return varname;
    }
    *oldstr += jmp;
    char *value = hash_map_get(vars, varname);
    if (value == NULL)
    {
        free(varname);
        return NULL;
    }

    char *copied = calloc(128, 1);
    strcpy(copied, value);
    free(varname);
    return copied;
}

void check_whitespace(char **oldstr, char **new_a)
{
    switch (**(oldstr + 1))
    {
    case 'n':
        **new_a = '\n';
        break;
    case 't':
        **new_a = '\t';
        break;
    default:
        break;
    }
}

static void verif_whitespace(char **oldstr, char **new_a)
{
    switch (*(*oldstr + 1))
    {
    case 'n':
        **new_a = '\n';
        break;
    case 't':
        **new_a = '\t';
        break;
    default:
        break;
    }
}

static int verif_quote(char **oldstr, char **new_a, int *quotings, int *escaped)
{
    if (**oldstr == '\'' && *escaped == 0 && *quotings != 2)
    {
        *quotings = (*quotings == 0) ? 1 : 0;
        *oldstr += 1;
        return 1;
    }
    if (**oldstr == '\"' && *escaped == 0 && *quotings != 1)
    {
        *quotings = (*quotings == 0) ? 2 : 0;
        *oldstr += 1;
        return 1;
    }
    if (**oldstr == '\\' && *escaped == 0 && *quotings != 1)
    {
        if (*quotings == 2)
        {
            verif_whitespace(oldstr, new_a);
            if (**new_a != '\0')
            {
                *new_a += 1;
                *oldstr += 2;
                return 1;
            }
        }
        *escaped = 1;
        *oldstr += 1;
        return 1;
    }
    return 0;
}

// Renvoie un pointeur malloc de la valeur expanded
char *expand(char *oldstr, struct hash_map *vars)
{
    char *toadd = calloc(128, 1);
    char *new_a = toadd;
    int quotings = 0;
    int escaped = 0;
    while (*oldstr != '\0')
    {
        if (verif_quote(&oldstr, &new_a, &quotings, &escaped))
            continue;
        if (*oldstr != '`' && *oldstr == '$' && escaped == 0 && quotings != 1)
        {
            if (*oldstr == '$')
                oldstr++;
            char *expanded = NULL;
            if (*oldstr == '(' )
                expanded = expand_command(&oldstr, vars, '(');
            else
                expanded = expand_var(&oldstr, vars);

            if (expanded == NULL)
            {
                free(expanded);
                continue;
            }
            for (size_t i = 0; i < strlen(expanded); i++)
            {
                *new_a = expanded[i];
                new_a++;
            }
            free(expanded);
            continue;
        }
        if (*oldstr == '`' && escaped == 0 && quotings != 1)
        {
            char *expanded = NULL;
            expanded = expand_command(&oldstr, vars, '`');

            if (expanded == NULL)
            {
                free(expanded);
                continue;
            }
            for (size_t i = 0; i < strlen(expanded); i++)
            {
                *new_a = expanded[i];
                new_a++;
            }
            free(expanded);
            continue;
        }
        if (escaped == 1)
            escaped = 0;
        *new_a = *oldstr;
        new_a++;
        oldstr++;
    }
    return toadd;
}
