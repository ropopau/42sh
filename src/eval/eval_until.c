#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int until_execute_command(struct puntil *puntil, struct hash_map *vars);

int until_create_pid(struct list_item *temp)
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

int *until_create_tableau_pid(struct puntil *puntil)
{
    struct list *list = puntil->redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = until_create_pid(temp);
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

int *until_create_tableau_save(struct puntil *puntil, int *tableau_pid)
{
    struct list *list = puntil->redir_list;
    int *tableau_save = malloc(list->size * sizeof(int));
    for (size_t i = 0; i < list->size; i++)
    {
        int dupli = dup(tableau_pid[i]);
        tableau_save[i] = dupli;
    }

    return tableau_save;
}

int *until_create_tableau_pid_ionumber(struct puntil *puntil)
{
    struct list *list = puntil->redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
        temp = temp->next;
    }
    return tableau_pid_ionumber;
}

int until_execute_redir(struct puntil *puntil, struct hash_map *vars)
{
    struct list *list = puntil->redir_list;
    int *tableau_pid =
        until_create_tableau_pid(puntil); // tableau des pids des fichiers
    if (tableau_pid == NULL)
    {
        return 1;
    }
    int *tableau_pid_ionumber =
        until_create_tableau_pid_ionumber(puntil); // tableau des pids des io
    int *tableau_save = until_create_tableau_save(
        puntil, tableau_pid_ionumber); // tableau pour save pid des io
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
    int ret = until_execute_command(puntil, vars);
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

int execute_until(struct puntil *puntil, struct hash_map *vars)
{
    if (puntil->redir_list->head != NULL)
    {
        return until_execute_redir(puntil, vars);
    }
    else
        return until_execute_command(puntil, vars);
}

int until_execute_command(struct puntil *puntil, struct hash_map *vars)
{
    int ret = 0;
    while (execute_compound_list(puntil->cond->cat.u_co_list, vars) != 0)
    {
        ret = execute_compound_list(puntil->pdo->cat.u_co_list, vars);
    }
    return ret;
}
