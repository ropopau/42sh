#include "mod_ast/parser.h"
#include "lexer/lexer.h"
#include <stdio.h>

int main(void)
{
    FILE *f = fopen("test", "r");
    struct lexer *lexer = lexer_new(f);
    struct ast *ast;
    enum parser_status status = parse(&ast,lexer);

}
