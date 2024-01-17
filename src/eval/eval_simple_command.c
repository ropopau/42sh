#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "eval.h"
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>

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
            int statval = 0;
            pid_t pid = fork();
            if (pid == 0){
                execvp(com->args[0], com->args);
                fprintf(stderr, "42sh: %s: command not found\n", com->args[0]);
                return 127;
            }
            else{
                wait(&statval);
                if (WIFEXITED(statval))
                {
                    return WEXITSTATUS(statval);
                }
                return statval;
            }
        }
    }
    return 2;
}
