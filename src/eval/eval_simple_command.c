#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int execute_command(struct simple_command *com)
{
    int ret = -1;
    if (strcmp(com->args[0], "echo") == 0)
        ret = echo(com->args);
    else if (strcmp(com->args[0], "true") == 0)
        ret = dtrue();
    else if (strcmp(com->args[0], "false") == 0)
        ret = dfalse();
    else
    {
        int statval = 0;
        pid_t pid = fork();
        if (pid == 0)
        {
            execvp(com->args[0], com->args);
            fprintf(stderr, "42sh: %s: command not found\n", com->args[0]);
            return 127;
        }
        else
        {
            wait(&statval);
            if (WIFEXITED(statval))
            {
                ret = WEXITSTATUS(statval);
            }
        }
    }

    if (ret >= 0)
        return ret;
    return 2;
}



int * create_tableau_pid(struct simple_command * com)
{
    struct list *list = com->redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = -1;
        if (strcmp(temp->item->cat.u_redir->value, ">") == 0 
                || strcmp(temp->item->cat.u_redir->value, ">|") == 0)
            file_fd = open(temp->item->cat.u_redir->file,
                           O_CREAT | O_TRUNC | O_WRONLY, 0755);
        if (strcmp(temp->item->cat.u_redir->value, ">>") == 0)
            file_fd = open(temp->item->cat.u_redir->file,
                           O_CREAT | O_APPEND | O_WRONLY, 0755);

        if (strcmp(temp->item->cat.u_redir->value, "<") == 0)
        {
            if((file_fd = open(temp->item->cat.u_redir->file, O_RDONLY)) == -1)
            {
                fprintf(stderr,"42sh: Error %s exists\n",temp->item->cat.u_redir->file);
                free(tableau_pid);
                return NULL;
            }
        }
        if(file_fd == -1)
        {
            fprintf(stderr,"42sh: Error can't open %s\n",temp->item->cat.u_redir->file);
            free(tableau_pid);
            return NULL;
        }
        tableau_pid[i] = file_fd;
        temp = temp->next;
    }
    return tableau_pid;
}


int * create_tableau_save(struct simple_command * com,int * tableau_pid)
{
    struct list *list = com->redir_list;
    int *tableau_save = malloc(list->size * sizeof(int));
    for (size_t i = 0; i < list->size; i++)
    {
        int dupli = dup(tableau_pid[i]);
        tableau_save[i] = dupli;
    }

    return tableau_save;
}

int * create_tableau_pid_ionumber(struct simple_command * com)
{
    struct list *list = com->redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item * temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
    }
    return tableau_pid_ionumber;
}


int execute_redir(struct simple_command *com)
{
    struct list *list = com->redir_list;
    int * tableau_pid = create_tableau_pid(com); // tableau des pids des fichiers
    if(tableau_pid == NULL)
    {
        return 1;
    }
    int * tableau_pid_ionumber = create_tableau_pid_ionumber(com); // tableau des pids des io
    int * tableau_save = create_tableau_save(com,tableau_pid_ionumber); // tableau pour save pid des io
    struct list_item * temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        if (strcmp(temp->item->cat.u_redir->value, ">") == 0
            || strcmp(temp->item->cat.u_redir->value, ">>") == 0)
        {
            dup2(tableau_pid[i], tableau_pid_ionumber[i]);
        }
        if (strcmp(temp->item->cat.u_redir->value, "<") == 0)
        {
            dup2(tableau_pid[i], temp->item->cat.u_redir->ionumber);
        }
        if (strcmp(temp->item->cat.u_redir->value, ">&") == 0)
        {
            dup2(atoi(temp->item->cat.u_redir->file), temp->item->cat.u_redir->ionumber);
        }
        temp = temp->next;
    }
    int ret = execute_command(com);
    for (size_t i = 0; i < list->size; i++)
    {
        dup2(tableau_save[i], tableau_pid_ionumber[i]);
        close(tableau_save[i]);
        close(tableau_pid[i]);
    }
    free(tableau_save);
    free(tableau_pid_ionumber);
    free(tableau_pid);
    return ret;
}

int execute_simple_command(struct simple_command *com)
{
    if (com->args[0] != NULL)
    {
        int i = 0;
        while (com->args[i] != NULL)
        {
            char *toadd = calloc(128, 1);
            char *new = toadd;

            char *old = com->args[i];

            while (*old != '\0')
            {
                // si on lit un simple quote
                if (*old == '\'')
                {
                    old++;
                    while (1)
                    {
                        if (*old == '\'')
                        {
                            old++;
                            break;
                        }
                        *new = *old;
                        old++;
                        new ++;
                    }
                }
                // Si on lit un double quote
                else if (*old == '\"')
                {
                    old++;
                    while (1)
                    {
                        if (*old == '\"')
                        {
                            old++;
                            break;
                        }
                        *new = *old;
                        old++;
                        new ++;
                    }
                }
                else
                {
                    *new = *old;
                    old++;
                    new ++;
                }
            }
            // On swap
            free(com->args[i]);
            com->args[i] = toadd;
            i++;
        }
        if (com->redir_list->head != NULL)
        {
            return execute_redir(com);
        }
        return execute_command(com);
    }
    return 2;
}
