#include "expand.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../parser/parser.h"
/*
static int get_varname(char *varname, char *oldstr){
    int cpt = 0;
    if (*oldstr == '{'){
        oldstr++;
        cpt++;
        while (*oldstr != '}'){
            *varname = *oldstr;
            varname++;
            oldstr++;
            cpt++;
        }
        oldstr++;
        cpt++;
    }
    else{
        while (*oldstr != '\0' && *oldstr != '\n' && *oldstr != '\"'){
            if (*oldstr == '\\' && *(oldstr + 1) == 'n')
                break;
            *varname = *oldstr;
            varname++;
            oldstr++;
            cpt++;
        }
    }
    return cpt;
}


*/
// {+asd}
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
        && !(*oldstr >= 'A' && *oldstr <= 'Z') && *oldstr != '_')
    {
        if (is_bracket)
            return -1;
        return cpt;
    }
    // Tant que la lettre correspond avec un nom de variable
    while ((*oldstr >= 'a' && *oldstr <= 'z')
           || (*oldstr >= 'A' && *oldstr <= 'Z')
           || (*oldstr >= '0' && *oldstr <= '9') || *oldstr == '_')
    {
        *varname = *oldstr;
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
        return varname;
    }
    *oldstr += jmp;

    char *value = hash_map_get(vars, varname);
    if (value == NULL)
    {
        for (int z = 0; z < 128; z++)
        {
            varname[z] = '\0';
        }
        return varname;
    }
    char *ret = expand(value, vars);
    free(varname);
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

char *expand(char *oldstr, struct hash_map *vars)
{
    char *toadd = calloc(128, 1);
    char *new_a = toadd;
    int quotings = 0;
    int escaped = 0;
    while (*oldstr != '\0')
    {
        if (*oldstr == '\'' && escaped == 0 && quotings != 2)
        {
            quotings = (quotings == 0) ? 1 : 0;
            oldstr++;
            continue;
        }
        if (*oldstr == '\"' && escaped == 0 && quotings != 1)
        {
            quotings = (quotings == 0) ? 2 : 0;
            oldstr++;
            continue;
        }
        if (*oldstr == '\\' && escaped == 0 && quotings != 1)
        {
            if (quotings == 2)
            {
                switch (*(oldstr + 1))
                {
                case 'n':
                    *new_a = '\n';
                    break;
                case 't':
                    *new_a = '\t';
                    break;
                default:
                    break;
                }
                if (*new_a != '\0')
                {
                    new_a++;
                    oldstr += 2;
                    continue;
                }
            }
            escaped = 1;
            oldstr++;
            continue;
        }
        if (*oldstr == '$' && escaped == 0 && quotings != 1)
        {
            oldstr++;
            char *expanded_var = expand_var(&oldstr, vars);
            if (expanded_var == NULL)
            {
                free(toadd);
                return NULL;
            }
            if (strlen(expanded_var) == 0)
            {
                free(expanded_var);
                *new_a = '$';
                new_a++;
                continue;
            }
            while (*expanded_var != '\0')
            {
                *new_a = *expanded_var;
                new_a++;
                expanded_var++;
            }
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
