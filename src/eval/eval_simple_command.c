#include "eval.h"
#include <stdio.h>
int execute_simple_command(struct simple_command * com)
{
    if(com->args[0] != NULL)
    {
        if(strcmp(com->args[0],"echo") == 0)
            return echo(com->args);
        else
        {
            fprintf(stderr,"42sh: %s: command not found\n",com->args[0]);
            return 0;
        }
    }
    return 0;
}
