#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../misc/expansions/expand.h"
#include "eval.h"

char *my_itoa(int value, char *s)
{
    if (value == 0)
    {
        s[0] = '0';
        s[1] = '\0';
        return s;
    }
    int digits = 0;

    int cp_value = value;

    if (value < 0)
    {
        cp_value *= (-1);
        *s = '-';
        digits++;
        value *= (-1);
    }

    while (cp_value != 0)
    {
        digits++;
        cp_value /= 10;
    }
    s[digits] = '\0';
    digits--;
    int val = value;
    while (val != 0)
    {
        int unite = val % 10;
        s[digits] = unite + '0';
        val = val / 10;
        digits--;
    }

    return s;
}

static void n_args2(size_t min, size_t max, struct simple_command *com,
                    struct hash_map *vars)
{
    int decalage = min;

    bool updated;
    for (size_t i = min; i < max; i++)
    {
        char *key = calloc(16, 1);
        char *value = calloc(128, 1);
        my_itoa(i - decalage, key);
        strcpy(value, com->args[i]);
        hash_map_insert(vars, key, value, &updated);
    }
    char *key_nb = calloc(16, 1);
    char *val_nb = calloc(128, 1);
    key_nb[0] = '#';
    int size = max - 1 - decalage;
    if (size < 0)
        size = 0;
    my_itoa(size, val_nb);
    hash_map_insert(vars, key_nb, val_nb, &updated);
}

int execute_command(struct simple_command *com, struct hash_map *vars)
{
    int ret = -1;
    if (com->args[0] == NULL)
        return 0;
    if (strcmp(com->args[0], "echo") == 0)
        ret = echo(com->args);
    else if (strcmp(com->args[0], "true") == 0)
        ret = dtrue();
    else if (strcmp(com->args[0], "false") == 0)
        ret = dfalse();
    else if (strcmp(com->args[0], "cd") == 0)
        ret = my_cd(com->args, vars);
    else if (strcmp(com->args[0], ".") == 0)
        ret = dot(com->args[1], vars);
    else if (strcmp(com->args[0], "exit") == 0)
        dexit(com->args[1], vars);
    else if (strcmp(com->args[0], "export") == 0)
        ret = pexport(com->args[1], vars);
    else if (strcmp(com->args[0], "unset") == 0)
        ret = unset(vars, com->args);
    else if (hash_map_func_get(vars->func, com->args[0]) != NULL)
    {
        struct hash_map *copy_vars = hash_map_dup(vars);
        n_args2(1, com->taille - 1, com, copy_vars);
        struct ast *func_body = hash_map_func_get(vars->func, com->args[0]);
        ret = execute_type_func(func_body, copy_vars);
        hash_map_free(copy_vars);
    }
    else
    {
        int statval = 0;
        pid_t pid = fork();
        if (pid == 0)
        {
            execvp(com->args[0], com->args);
            fprintf(stderr, "42sh: %s: command not found\n", com->args[0]);
            exit(127);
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
    ret = (ret >= 0) ? ret : 2;
    my_itoa(ret, hash_map_get(vars, "?"));
    return ret;
}

int create_pid(struct list_item *temp)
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

int *create_tableau_pid(struct simple_command *com)
{
    struct list *list = com->redir_list;
    int *tableau_pid = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        int file_fd = create_pid(temp);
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

int *create_tableau_save(struct simple_command *com, int *tableau_pid)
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

int *create_tableau_pid_ionumber(struct simple_command *com)
{
    struct list *list = com->redir_list;
    int *tableau_pid_ionumber = malloc(list->size * sizeof(int));
    struct list_item *temp = list->head;
    for (size_t i = 0; i < list->size; i++)
    {
        tableau_pid_ionumber[i] = temp->item->cat.u_redir->ionumber;
        temp = temp->next;
    }
    return tableau_pid_ionumber;
}

int execute_redir(struct simple_command *com, struct hash_map *vars)
{
    struct list *list = com->redir_list;
    int *tableau_pid = create_tableau_pid(com); // tableau des pids des fichiers
    if (tableau_pid == NULL)
    {
        return 1;
    }
    int *tableau_pid_ionumber =
        create_tableau_pid_ionumber(com); // tableau des pids des io
    int *tableau_save = create_tableau_save(
        com, tableau_pid_ionumber); // tableau pour save pid des io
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
    int ret = execute_command(com, vars);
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

static void free_cpy(struct simple_command *com)
{
    int i = 0;
    while (com->args[i] != NULL)
    {
        free(com->args[i]);
        i++;
    }
    free(com->args);
    free(com);
}

static struct simple_command *cpy_com(struct simple_command *com)
{
    struct simple_command *new = malloc(sizeof(struct simple_command));
    size_t oldtaille = com->taille;

    char **new_args = calloc(oldtaille, sizeof(char *));

    for (size_t i = 0; i < oldtaille - 1; i++)
    {
        char *argi = calloc(128, 1);
        strcpy(argi, com->args[i]);
        new_args[i] = argi;
    }

    new->taille = oldtaille;
    new->args = new_args;
    new->redir_list = com->redir_list;
    return new;
}

int execute_simple_command(struct simple_command *com, struct hash_map *vars)
{
    if (com->args[0] != NULL)
    {
        struct simple_command *cpy = cpy_com(com);
        int i = 0;
        int nb_null = 0;
        while (cpy->args[i] != NULL)
        {
            char *toadd = expand(cpy->args[i], vars);
            free(cpy->args[i]);
            if (strlen(toadd) == 0)
            {
                nb_null++;
                free(toadd);
                cpy->args[i] = NULL;
            }
            else
                cpy->args[i] = toadd;
            i++;
        }
        char **new_args = calloc(cpy->taille - nb_null, sizeof(char *));
        int ind_new = 0;
        for (size_t j = 0; j < cpy->taille; j++)
        {
            if (cpy->args[j] != NULL)
            {
                new_args[ind_new] = cpy->args[j];
                ind_new++;
            }
        }
        free(cpy->args);
        cpy->args = new_args;
        cpy->taille = cpy->taille - nb_null;
        int ret;
        if (com->varlist != NULL && com->varlist->to_env == 1)
            set_to_env(com->varlist, vars);

        if (com->redir_list->head != NULL)
            ret = execute_redir(cpy, vars);
        else
            ret = execute_command(cpy, vars);
        free_cpy(cpy);
        return ret;
    }
    return 2;
}
