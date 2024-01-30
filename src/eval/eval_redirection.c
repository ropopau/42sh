#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int redir_list_create_pid(struct list_item *temp)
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

int *redir_list_create_tableau_pid(struct list *redir_list)
{
    struct list *list = redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = redir_list_create_pid(temp);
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

int *redir_list_create_tableau_save(struct list *redir_list, int *tableau_pid)
{
    struct list *list = redir_list;
    int *tableau_save = malloc(list->size * sizeof(int));
    for (size_t i = 0; i < list->size; i++)
    {
        int dupli = dup(tableau_pid[i]);
        tableau_save[i] = dupli;
    }

    return tableau_save;
}

int *redir_list_create_tableau_pid_ionumber(struct list *redir_list)
{
    struct list *list = redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
        temp = temp->next;
    }
    return tableau_pid_ionumber;
}
int execute_redir_list(struct list *redir_list)
{
    struct list *list = redir_list;
    int *tableau_pid = redir_list_create_tableau_pid(
        redir_list); // tableau des pids des fichiers
    if (tableau_pid == NULL)
    {
        return 1;
    }
    int *tableau_pid_ionumber = redir_list_create_tableau_pid_ionumber(
        redir_list); // tableau des pids des io
    int *tableau_save = redir_list_create_tableau_save(
        redir_list, tableau_pid_ionumber); // tableau pour save pid des io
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
    for (size_t i = 0; i < list->size; i++)
    {
        dup2(tableau_save[list->size - 1 - i],
             tableau_pid_ionumber[list->size - 1 - i]);
        close(tableau_save[list->size - 1 - i]);
    }
    free(tableau_save);
    free(tableau_pid_ionumber);
    free(tableau_pid);
    return 0;
}
