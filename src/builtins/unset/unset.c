#include "unset.h"

int unset(struct hash_map *vars, char **args)
{
    char *options = NULL;
    char *name = NULL;

    for (int i = 1; args[i]; i++)
    {
        if (args[i][0] == '-')
            options = args[i];
        else
        {
            name = args[i];
            break;
        }
    }
    if (!name)
    {
        fprintf(stderr, "unset: missing variable or function name\n");
        return -1;
    }
    int is_func = 0;
    int is_var = 0;

    if (options)
    {
        if (strcmp(options, "-v") == 0)
            is_var = 1;

        else if (strcmp(options, "-f") == 0)
            is_func = 1;
    }
    else
        is_var = 1;

    if (is_var)
        return hash_map_remove(vars, name);

    else if (is_func)
        return hash_map_remove(vars, name); // Reste à faire les fonctions

    return -1;
}
