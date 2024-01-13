#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *create_input(int argc, char *argv[])
{
    FILE *file;
    if (argc == 2) // File
    {
        if ((file = fopen(argv[1], "r")) == NULL)
        {
            // Invalid File
            fprintf(stderr, "Error: Usage Invalid file\n");
            return NULL;
        }
        return file;
    }
    else if (argc == 3) // Request
    {
        if (!strcmp("-c", argv[1]))
        {
            if ((file = fmemopen(argv[2], strlen(argv[2]) + 1, "r")) == NULL)
            {
                goto error;
            }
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
