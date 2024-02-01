#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int exec_pipe(struct list *list, struct hash_map *vars);

int execute_pipe(struct list *list, struct hash_map *vars)
{
    int ret = 0;
    if (list == NULL || list->head == NULL)
        return -1;
    struct list_item *temp = list->head;
    if (temp->next == NULL && temp->item != NULL)
    {
        if (temp->item->type == u_simple_command)
            ret =
                execute_simple_command(temp->item->cat.u_simple_command, vars);
        if (temp->item->type == u_if)
            ret = execute_if(temp->item->cat.u_if, vars);
        if (temp->item->type == u_while)
            ret = execute_while(temp->item->cat.u_while, vars);
        if (temp->item->type == u_until)
            ret = execute_until(temp->item->cat.u_until, vars);
        if (temp->item->type == u_var_and_redir)
            ret = execute_var_and_redir(temp->item->cat.u_var_and_redir, vars);
        if (temp->item->type == u_co_list)
            ret = execute_compound_list(temp->item->cat.u_co_list, vars);
        if (temp->item->type == u_for)
            ret = execute_for(temp->item->cat.u_for, vars);
        if (temp->item->type == u_func)
            ret = execute_func(temp->item->cat.u_func, vars);

    }
    else
        ret = exec_pipe(list, vars);
    if (list->neg != NULL)
        return !ret;
    return ret;
}

static int execute_by_type(struct list_item *temp, struct hash_map *vars)
{
    int ret = 0;
    if (temp->item->type == u_simple_command)
        ret = execute_simple_command(temp->item->cat.u_simple_command, vars);
    if (temp->item->type == u_if)
        ret = execute_if(temp->item->cat.u_if, vars);
    if (temp->item->type == u_while)
        ret = execute_while(temp->item->cat.u_while, vars);
    if (temp->item->type == u_until)
        ret = execute_until(temp->item->cat.u_until, vars);
    if (temp->item->type == u_var_and_redir)
        ret = execute_var_and_redir(temp->item->cat.u_var_and_redir, vars);
    if (temp->item->type == u_redir_list)
        ret = execute_redir_list(temp->item->cat.u_redir_list);
    if (temp->item->type == u_co_list)
        ret = execute_compound_list(temp->item->cat.u_co_list, vars);
    if (temp->item->type == u_for)
        ret = execute_for(temp->item->cat.u_for, vars);
    if (temp->item->type == u_func)
        ret = execute_func(temp->item->cat.u_func, vars);
    return ret;
}

int exec_pipe(struct list *list, struct hash_map *vars)
{
    int prev_pipe[2] = { -1, -1 };
    int new_pipe[2];
    int status = 0;
    for (struct list_item *temp = list->head; temp != NULL; temp = temp->next)
    {
        if (pipe(new_pipe) == -1)
            exit(2);
        pid_t pid = fork();
        if (pid == -1)
            exit(2);
        else if (pid == 0)
        {
            int ret = 0;
            close(prev_pipe[1]);
            if (temp != list->head)
            {
                dup2(prev_pipe[0], STDIN_FILENO);
                close(prev_pipe[0]);
            }
            close(new_pipe[0]);
            if (temp->next != NULL)
                dup2(new_pipe[1], STDOUT_FILENO);
            close(new_pipe[1]);

            ret = execute_by_type(temp, vars);
            exit(ret);
        }
        else
        {
            close(prev_pipe[0]);
            if (temp != list->head)
                close(prev_pipe[1]);
            prev_pipe[0] = new_pipe[0];
            prev_pipe[1] = new_pipe[1];
        }
    }
    close(prev_pipe[0]);
    close(prev_pipe[1]);
    for (struct list_item *temp = list->head; temp != NULL; temp = temp->next)
        wait(&status);
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    return 0;
}
