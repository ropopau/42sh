#ifndef EVAL_H
#define EVAL_H

#include "../parser/ast.h"
#include "../builtins/echo.h"
#include <string.h>
void execute_ast(struct ast * ast);
void execute_list(struct list *list);
void execute_simple_command(struct simple_command * com);


#endif // EVAL_H
