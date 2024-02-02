#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "../eval/eval.h"
#include "../misc/hash_map/hash_map.h"

// min = 2 ou 3
static void n_args(int min, int max, char **argv, struct hash_map *vars)
{
    int decalage = min;

    bool updated;
    for (int i = min; i < max; i++)
    {
        char *key = calloc(16, 1);
        char *value = calloc(128, 1);
        my_itoa(i - decalage, key);
        strcpy(value, argv[i]);
        hash_map_insert(vars, key, value, &updated);
    }
    char *key_nb = calloc(16, 1);
    char *val_nb = calloc(128, 1);
    key_nb[0] = '#';
    int size = max - 1 - decalage;
    if (size < 0)
        size = 0;
    my_itoa(size, val_nb);
    hash_map_insert(vars, key_nb, val_nb, &updated);
}

FILE *create_input(int argc, char *argv[], struct hash_map *vars)
{
    FILE *file;
    if (argc >= 2) // File
    {
        if (!strcmp("-c", argv[1]))
        {
            if ((file = fmemopen(argv[2], strlen(argv[2]) + 1, "r")) == NULL)
            {
                goto error;
            }
            n_args(3, argc, argv, vars);
            return file;
        }
        else
        {
            if ((file = fopen(argv[1], "r")) == NULL)
            {
                // Invalid File
                fprintf(stderr, "Error: Usage Invalid file\n");
                return NULL;
            }
            n_args(1, argc, argv, vars);
            return file;
        }
    }
    else if (argc == 1) // Standard Input
    {
        return stdin;
    }

    // Invalid Usage

error:
    fprintf(stderr, "Error: Usage 42sh [OPTIONS] [SCRIPT] [ARGUMENTS ...]\n");
    return NULL;
}
