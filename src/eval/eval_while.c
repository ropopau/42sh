#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int while_execute_command(struct pwhile *pwhile, struct hash_map *vars);

int while_create_pid(struct list_item *temp)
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

int *while_create_tableau_pid(struct pwhile *pwhile)
{
    struct list *list = pwhile->redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = while_create_pid(temp);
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

int *while_create_tableau_save(struct pwhile *pwhile, int *tableau_pid)
{
    struct list *list = pwhile->redir_list;
    int *tableau_save = malloc(list->size * sizeof(int));
    for (size_t i = 0; i < list->size; i++)
    {
        int dupli = dup(tableau_pid[i]);
        tableau_save[i] = dupli;
    }

    return tableau_save;
}

int *while_create_tableau_pid_ionumber(struct pwhile *pwhile)
{
    struct list *list = pwhile->redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
        temp = temp->next;
    }
    return tableau_pid_ionumber;
}

int while_execute_redir(struct pwhile *pwhile, struct hash_map *vars)
{
    struct list *list = pwhile->redir_list;
    int *tableau_pid =
        while_create_tableau_pid(pwhile); // tableau des pids des fichiers
    if (tableau_pid == NULL)
    {
        return 1;
    }
    int *tableau_pid_ionumber =
        while_create_tableau_pid_ionumber(pwhile); // tableau des pids des io
    int *tableau_save = while_create_tableau_save(
        pwhile, tableau_pid_ionumber); // tableau pour save pid des io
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
    int ret = while_execute_command(pwhile, vars);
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

int execute_while(struct pwhile *pwhile, struct hash_map *vars)
{
    if (pwhile->redir_list->head != NULL)
    {
        return while_execute_redir(pwhile, vars);
    }
    else
        return while_execute_command(pwhile, vars);
}

int while_execute_command(struct pwhile *pwhile, struct hash_map *vars)
{
    int ret = 0;
    while (execute_compound_list(pwhile->cond->cat.u_co_list, vars) == 0)
    {
        ret = execute_compound_list(pwhile->pdo->cat.u_co_list, vars);
    }
    return ret;
}
