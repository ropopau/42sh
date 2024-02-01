#define _POSIX_C_SOURCE 200809L

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../misc/expansions/expand.h"
#include "eval.h"

void set_to_env(struct varlist *varlist, struct hash_map *vars)
{
    struct varlist_item *actu = varlist->head;
    while (actu != NULL)
    {
        char *copied = calloc(128, 1);
        strcpy(copied, actu->value);
        char *ret = expand(copied, vars);
        free(copied);
        free(actu->value);
        actu->value = ret;
        setenv(actu->key, actu->value, 1);
        actu = actu->next;
    }
}

// a=2 --> a=3
void set_to_hash(struct varlist *varlist, struct hash_map *vars)
{
    struct varlist_item *actu = varlist->head;
    while (actu != NULL)
    {
        bool updated;
        
        char *copied = calloc(128, 1);
        
        strcpy(copied, actu->value);
        // Creer un nouveau malloc
        char *ret = expand(copied, vars);
        free(copied);
        free(actu->value);
        actu->value = ret;
        
        hash_map_insert(vars, actu->key, actu->value, &updated);
        actu = actu->next;
    }
}

int execute_var_and_redir(struct var_and_redir *var, struct hash_map *vars){
    int ret = 0;
    ret = execute_redir_list(var->redir_list);
    if (var->varlist->to_env == 1)
        set_to_env(var->varlist, vars);
    if (var->varlist->to_env == 0)
        set_to_hash(var->varlist, vars);

    return ret;
}
