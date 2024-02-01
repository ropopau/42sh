
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int co_list_execute_command(struct co_list *list, struct hash_map *vars);

int co_list_create_pid(struct list_item *temp)
{
    int file_fd = -1;
    if (strcmp(temp->item->cat.u_redir->value, ">") == 0)
    {
        file_fd = open(temp->item->cat.u_redir->file,
                       O_CREAT | O_TRUNC | O_WRONLY, 0755);
    }
    else if (strcmp(temp->item->cat.u_redir->value, ">|") == 0)
    {
        file_fd = open(temp->item->cat.u_redir->file,
                       O_CREAT | O_TRUNC | O_WRONLY, 0755);
    }
    else if (strcmp(temp->item->cat.u_redir->value, "<>") == 0)
    {
        file_fd = open(temp->item->cat.u_redir->file, O_CREAT | O_WRONLY, 0755);
    }
    else if (strcmp(temp->item->cat.u_redir->value, ">>") == 0)
        file_fd = open(temp->item->cat.u_redir->file,
                       O_CREAT | O_APPEND | O_WRONLY, 0755);
    return file_fd;
}

int *co_list_create_tableau_pid(struct co_list *co_list)
{
    struct list *list = co_list->redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = co_list_create_pid(temp);
        if (strcmp(temp->item->cat.u_redir->value, "<") == 0)
        {
            if ((file_fd = open(temp->item->cat.u_redir->file, O_RDONLY)) == -1)
            {
                fprintf(stderr, "42sh: Error %s exists\n",
                        temp->item->cat.u_redir->file);
                free(tableau_pid);
                return NULL;
            }
        }
        else if (strcmp(temp->item->cat.u_redir->value, ">&") == 0
                 || strcmp(temp->item->cat.u_redir->value, "<&") == 0)
        {
            if (atoi(temp->item->cat.u_redir->file) != 0
                || strcmp(temp->item->cat.u_redir->file, "0") == 0)
            {
                file_fd = atoi(temp->item->cat.u_redir->file);
                if (fcntl(file_fd, F_GETFD) < 0)
                {
                    fprintf(stderr, "42sh: Bad fd %s \n",
                            temp->item->cat.u_redir->file);
                    free(tableau_pid);
                    return NULL;
                }
            }
            else
            {
                fprintf(stderr, "42sh: %s ambiguous redirect \n",
                        temp->item->cat.u_redir->file);
                free(tableau_pid);
                return NULL;
            }
        }
        if (file_fd == -1)
        {
            fprintf(stderr, "42sh: Error can't open %s\n",
                    temp->item->cat.u_redir->file);
            free(tableau_pid);
            return NULL;
        }
        tableau_pid[i] = file_fd;
        temp = temp->next;
    }
    return tableau_pid;
}

int *co_list_create_tableau_save(struct co_list *co_list, int *tableau_pid)
{
    struct list *list = co_list->redir_list;
    int *tableau_save = malloc(list->size * sizeof(int));
    for (size_t i = 0; i < list->size; i++)
    {
        int dupli = dup(tableau_pid[i]);
        tableau_save[i] = dupli;
    }

    return tableau_save;
}

int *co_list_create_tableau_pid_ionumber(struct co_list *co_list)
{
    struct list *list = co_list->redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
        temp = temp->next;
    }
    return tableau_pid_ionumber;
}

int co_list_execute_redir(struct co_list *co_list, struct hash_map *vars)
{
    struct list *list = co_list->redir_list;
    int *tableau_pid =
        co_list_create_tableau_pid(co_list); // tableau des pids des fichiers
    if (tableau_pid == NULL)
    {
        return 1;
    }
    int *tableau_pid_ionumber =
        co_list_create_tableau_pid_ionumber(co_list); // tableau des pids des io
    int *tableau_save = co_list_create_tableau_save(
        co_list, tableau_pid_ionumber); // tableau pour save pid des io
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        if (strcmp(temp->item->cat.u_redir->value, ">") == 0
            || strcmp(temp->item->cat.u_redir->value, ">|") == 0
            || strcmp(temp->item->cat.u_redir->value, ">>") == 0
            || strcmp(temp->item->cat.u_redir->value, "<") == 0
            || strcmp(temp->item->cat.u_redir->value, ">&") == 0)
        {
            dup2(tableau_pid[i], tableau_pid_ionumber[i]);
        }
        if (strcmp(temp->item->cat.u_redir->value, "<&") == 0)
        {
            dup2(tableau_pid_ionumber[i], tableau_pid[i]);
        }
        temp = temp->next;
    }
    int ret = co_list_execute_command(co_list, vars);
    for (size_t i = 0; i < list->size; i++)
    {
        dup2(tableau_save[list->size - 1 - i],
             tableau_pid_ionumber[list->size - 1 - i]);
        close(tableau_save[list->size - 1 - i]);
    }
    free(tableau_save);
    free(tableau_pid_ionumber);
    free(tableau_pid);
    return ret;
}

int execute_compound_list(struct co_list *list, struct hash_map *vars)
{
    int ret = 0;
    if (list->is_subshell == 1)
    {
        int statval = 0;
        pid_t pid = fork();
        if (pid == 0)
        {
            if (list->redir_list->head != NULL)
            {
                ret = co_list_execute_command(list, vars);
                hash_map_free(vars);
                exit(ret);
            }
            else
            {
                ret = co_list_execute_command(list, vars);
                hash_map_func_free(vars->func);
                hash_map_free(vars);
                exit(ret);
            }
        }
        else
        {
            waitpid(pid, &statval, 0);
            if (WIFEXITED(statval))
            {
                return WEXITSTATUS(statval);
            }
            return 2;
        }
    }
    if (list->redir_list->head != NULL)
    {
        return co_list_execute_redir(list, vars);
    }
    else
        return co_list_execute_command(list, vars);
}

int co_list_execute_command(struct co_list *list, struct hash_map *vars)
{
    if (list == NULL || list->head == NULL)
        return 0;
    struct co_list_item *temp = list->head;
    while (temp->next != NULL)
    {
        if (temp->item->type == u_and_or)
            execute_and_or(temp->item->cat.u_and_or, vars);
        if (temp->item->type == u_simple_command)
            execute_simple_command(temp->item->cat.u_simple_command, vars);
        if (temp->item->type == u_if)
            execute_if(temp->item->cat.u_if, vars);
        if (temp->item->type == u_while)
            execute_while(temp->item->cat.u_while, vars);
        if (temp->item->type == u_until)
            execute_until(temp->item->cat.u_until, vars);
        if (temp->item->type == u_for)
            execute_for(temp->item->cat.u_for, vars);
        if (temp->item->type == u_pipe)
            execute_pipe(temp->item->cat.u_pipe, vars);
        temp = temp->next;
    }
    if (temp->item->type == u_simple_command)
        return execute_simple_command(temp->item->cat.u_simple_command, vars);
    else if (temp->item->type == u_pipe)
        return execute_pipe(temp->item->cat.u_pipe, vars);
    else if (temp->item->type == u_and_or)
        return execute_and_or(temp->item->cat.u_and_or, vars);

    else if (temp->item->type == u_if)
        return execute_if(temp->item->cat.u_if, vars);
    else if (temp->item->type == u_while)
        return execute_while(temp->item->cat.u_while, vars);
    else if (temp->item->type == u_until)
        return execute_until(temp->item->cat.u_until, vars);

    return 0;
}
