#define _POSIX_C_SOURCE 200112L
#include "export.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int pexport(char *s, struct hash_map *vars)
{
    size_t i = 0;
    while (s[i] != '=' && s[i] != '\0')
        i++;
    char *name = malloc(sizeof(char) * (i));
    strncpy(name, s, i);
    char *value = malloc(sizeof(char) * (strlen(s) - i));
    i++;
    int c = 0;
    int quote = 0;
    if (s[i] == '\'')
    {
        quote = 1;
        i++;
    }
    if (s[i] == '"')
    {
        quote = 2;
        i++;
    }
    while (i < strlen(s) + 1)
    {
        value[c] = s[i];
        c++;
        i++;
    }
    if ((quote == 1) && s[i] != '\'')
    {
        fprintf(stderr,
                "42sh: unexpected EOF while looking for matching `''\n");
        free(name);
        free(value);
        return 2;
    }
    if ((quote == 2) && s[i] != '"')
    {
        fprintf(stderr,
                "42sh: unexpected EOF while looking for matching `\"'\n");
        free(name);
        free(value);
        return 2;
    }
    setenv(name, value, 1);
    bool updated;
    hash_map_insert(vars, name, value, &updated);
    free(name);
    free(value);
    return 0;
}
