#ifndef EVAL_H
#define EVAL_H

#include <string.h>

#include "builtins/bool/dbool.h"
#include "builtins/cd/cd.h"
#include "builtins/dot/dot.h"
#include "builtins/echo/echo.h"
#include "builtins/exit/exit.h"
#include "builtins/export/export.h"
#include "builtins/unset/unset.h"
#include "misc/hash_map/hash_map.h"
#include "parser/parser.h"

int execute_list(struct list *list, struct hash_map *vars);
int execute_simple_command(struct simple_command *com, struct hash_map *vars);
int execute_ast(struct ast *ast, struct hash_map *vars);
int execute_if(struct pif *pif, struct hash_map *vars);
int execute_while(struct pwhile *pwhile, struct hash_map *vars);
int execute_until(struct puntil *puntil, struct hash_map *vars);
int execute_compound_list(struct co_list *list, struct hash_map *vars);
int execute_pipe(struct list *list, struct hash_map *vars);
int execute_and_or(struct and_or *and_or, struct hash_map *vars);
int execute_redir_list(struct list *redir_list);
int execute_for(struct pfor *pfor, struct hash_map *vars);
int execute_func(struct func *func, struct hash_map *vars);
int execute_type_func(struct ast * ast ,struct hash_map *vars);
int execute_var_and_redir(struct var_and_redir *var, struct hash_map *vars);
void set_to_hash(struct varlist *varlist, struct hash_map *vars);
void set_to_env(struct varlist *varlist, struct hash_map *vars);


char *my_itoa(int value, char *s);
#endif // EVAL_H
