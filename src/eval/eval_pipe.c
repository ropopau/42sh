#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "eval.h"

int exec_pipe(struct list *list);

int execute_pipe(struct list *list)
{
    int ret = 0;
    if (list == NULL || list->head == NULL)
        return -1;
    struct list_item *temp = list->head;
    if (temp->next == NULL)
    {
        if (temp->item->type == u_simple_command)
        {
            ret = execute_simple_command(temp->item->cat.u_simple_command);
        }
        if (temp->item->type == u_if)
        {
            ret = execute_if(temp->item->cat.u_if);
        }
        if (temp->item->type == u_while)
        {
            ret = execute_while(temp->item->cat.u_while);
        }
        if (temp->item->type == u_until)
        {
            ret = execute_until(temp->item->cat.u_until);
        }
    }
    else
        ret = exec_pipe(list);
    if (list->neg != NULL)
        return !ret;
    return ret;
}

int exec_pipe(struct list *list)
{
    int prev_pipe[2] = { -1, -1 };
    int new_pipe[2];
    int status = 0;
    for (struct list_item *temp = list->head; temp != NULL; temp = temp->next)
    {
        if (pipe(new_pipe) == -1)
        {
            exit(2);
        }
        pid_t pid = fork();

        if (pid == -1)
        {
            exit(2);
        }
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
            {
                dup2(new_pipe[1], STDOUT_FILENO);
            }
            close(new_pipe[1]);

            if (temp->item->type == u_simple_command)
            {
                ret = execute_simple_command(temp->item->cat.u_simple_command);
            }
            if (temp->item->type == u_if)
            {
                ret = execute_if(temp->item->cat.u_if);
            }
            if (temp->item->type == u_while)
            {
                ret = execute_while(temp->item->cat.u_while);
            }
            if (temp->item->type == u_until)
            {
                ret = execute_until(temp->item->cat.u_until);
            }

            return ret;
        }
        else
        {
            close(prev_pipe[0]);
            if (temp != list->head)
            {
                close(prev_pipe[1]);
            }

            prev_pipe[0] = new_pipe[0];
            prev_pipe[1] = new_pipe[1];
        }
    }

    close(prev_pipe[0]);
    close(prev_pipe[1]);

    for (struct list_item *temp = list->head; temp != NULL; temp = temp->next)
    {
        wait(&status);
    }
    if (WIFEXITED(status))
    {
        return WEXITSTATUS(status);
    }
    return 0;
}
