#include "unset.h"

int unset(struct hash_map *vars, char **args)
{
    char *options = NULL;
    char **names = malloc(sizeof(char *) * 20);
    int e = 0;
    for (int i = 1; args[i]; i++)
    {
        if (args[i][0] == '-')
            options = args[i];
        else
        {
            names[e] = args[i];
            e++;
        }
    }
    if (!names)
        errx(-1, "unset: missing variable or function name");
    int is_func = 0;
    int is_var = 0;

    if (options)
    {
        if (strcmp(options, "-v") == 0)
            is_var = 1;

        else if (strcmp(options, "-f") == 0)
            is_func = 1;
        else
            errx(-1, "unset: %s: invalid option", options);
    }
    else
        is_var = 1;
    // Remove braces if present
    int i = e;
    e = 0;
    while (e < i)
    {
        size_t names_len = strlen(names[e]);
        if (names_len > 2 && names[e][0] == '{'
            && names[e][names_len - 1] == '}')
            names[e] = strndup(names[e] + 1, names_len - 2);

        char *token = strtok(names[e], ",");
        if (is_var || is_func)
        {
            // Unset each variable
            while (token)
            {
                int res = hash_map_remove(vars, token);
                if (res == 0)
                    fprintf(stderr, "unset: variable %s not found\n", token);
                token = strtok(NULL, ",");
            }
        }
        e++;
    }
    free(names);
    return 0;
}
