#ifndef EVAL_H
#define EVAL_H

#include <string.h>

#include "builtins/bool/dbool.h"
#include "builtins/echo/echo.h"
#include "parser/ast.h"
int execute_list(struct list *list);
int execute_simple_command(struct simple_command *com);
int execute_ast(struct ast *ast);
int execute_if(struct pif *pif);
int execute_while(struct pwhile *pwhile);
int execute_until(struct puntil *puntil);
int execute_compound_list(struct co_list *list);
int execute_pipe(struct list *list);
int execute_and_or(struct and_or *and_or);

#endif // EVAL_H
