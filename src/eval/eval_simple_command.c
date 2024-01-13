#include <stdio.h>

#include "eval.h"
int execute_simple_command(struct simple_command *com)
{
    if (com->args[0] != NULL)
    {
        if (strcmp(com->args[0], "echo") == 0)
            return echo(com->args);
        else if (strcmp(com->args[0], "true") == 0)
            return dtrue();
        else if (strcmp(com->args[0], "false") == 0)
            return dfalse();
        else
        {
            fprintf(stderr, "42sh: %s: command not found\n", com->args[0]);
            return 0;
        }
    }
    return 0;
}
