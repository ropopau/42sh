#include "eval.h"
static void simple_free(struct co_list_item *actu){
    if (actu == NULL)
        return;
    simple_free(actu->next);
    free(actu);

}

int execute_for(struct pfor *pfor, struct hash_map *vars)
{
    // Nombre d'arguments
    size_t size = pfor->range->cat.u_simple_command->taille;
    int ret = 0;
    if (!pfor->range)
        return ret;
    struct co_list *new;
    bool updated;
    // Index elements
    size_t e = 1;
    while (e < size - 1)
    {
        // Nom de la variable a expand
        char *var_name = calloc(128, sizeof(char)); // i
        strcpy(var_name, pfor->name);
        
        // On recupere l element suivant dans l iteration
        char *var_value = calloc(128, sizeof(char)); // 1 2 3 4 5
        strcpy(var_value, pfor->range->cat.u_simple_command->args[e]);
        printf("var: name: %s AND value: %s\n", var_name, var_value);
        // On ajoute ou ecrease la valeur de la variable nam
        hash_map_insert(vars, var_name, var_value, &updated);
        
        new = create_co_list();
        struct co_list_item *actu = pfor->pdo->cat.u_co_list->head;
        while (actu != NULL){
            co_append_list(new, actu->item);
            actu = actu->next;
        }
        ret = execute_compound_list(new, vars);
        e++;
        free_list(new->redir_list);
        struct co_list_item *tg = new->head;
        simple_free(tg);
        free(new);
    }
    return ret;
}
