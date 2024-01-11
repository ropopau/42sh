#ifndef EVAL_H
#define EVAL_H

#include "parser/ast.h"
#include "builtins/echo/echo.h"
#include <string.h>
void execute_list(struct list *list);
void execute_simple_command(struct simple_command * com);
void execute_ast(struct ast * ast);


#endif // EVAL_H
