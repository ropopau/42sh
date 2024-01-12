#ifndef EVAL_H
#define EVAL_H

#include "parser/ast.h"
#include "builtins/echo/echo.h"
#include "builtins/bool/dbool.h"
#include <string.h>
void execute_list(struct list *list);
int execute_simple_command(struct simple_command * com);
void execute_ast(struct ast * ast);
int execute_if(struct pif *pif);
int execute_compound_list(struct co_list * list);
#endif // EVAL_H
