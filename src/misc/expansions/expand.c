#include "expand.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../parser/parser.h"


// Recupere le nom de la valeur
static int get_varname(char *varname, char *oldstr)
{
    int cpt = 0;
    int is_bracket = 0;
    if (*oldstr == '{')
    {
        oldstr++;
        cpt++;
        is_bracket = 1;
    }
    // Si la variable commence mal,
    if (!(*oldstr >= 'a' && *oldstr <= 'z')
        && !(*oldstr >= 'A' && *oldstr <= 'Z') 
        && !(*oldstr >= '0' && *oldstr <= '9') 
        && *oldstr != '_' 
        && *oldstr != '@' && *oldstr != '*' && *oldstr != '?' &&
        *oldstr != '$' && *oldstr != '#')
    {
        if (is_bracket)
            return -1;
        return cpt;
    }
    *varname = *oldstr;
    varname++;
    oldstr++;
    cpt++;
    // Tant que la lettre correspond avec un nom de variable
    while ((*oldstr >= 'a' && *oldstr <= 'z')
           || (*oldstr >= 'A' && *oldstr <= 'Z')
           || (*oldstr >= '0' && *oldstr <= '9') || *oldstr == '_')
    {
        *varname = *oldstr;
        varname++;
        oldstr++;
        cpt++;
    }

    if (is_bracket)
    {
        if (*oldstr != '}')
            return -1;
        oldstr++;
        cpt++;
    }
    return cpt;
}

char *expand_var(char **oldstr, struct hash_map *vars)
{
    char *varname = calloc(128, 1);
    int jmp = get_varname(varname, *oldstr);
    if (jmp == -1)
    {
        free(varname);
        return NULL;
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
    char *ret = expand(copied, vars);
    free(copied);
    return ret;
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


static void verif_whitespace(char **oldstr, char **new_a){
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

static int verif_quote(char **oldstr, char **new_a, int *quotings, int *escaped){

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
        if (*oldstr == '$' && escaped == 0 && quotings != 1)
        {   
            oldstr++;

            char *expanded = expand_var(&oldstr, vars);
            if (expanded == NULL){
                free(expanded);
                *new_a = '$';
                continue;
            }
            for (size_t i = 0; i < strlen(expanded); i++){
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
