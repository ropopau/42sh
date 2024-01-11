#include "eval.h"
#include <stdio.h>
void execute_simple_command(struct simple_command * com)
{
    if(com->args[0] != NULL)
    {
        if(strcmp(com->args[0],"echo") == 0)
            echo(com->args);
        else
        {
            fprintf(stderr,"42sh: %s: command not found\n",com->args[0]);
        }
    }

}
