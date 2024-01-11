#include "eval/eval.h"
#include "parser/parser.h"
#include "lexer/lexer.h"
#include "usage/usage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "builtins/echo.h"


int main(int argc,char *argv[])
{
    FILE * f = create_input(argc,argv);
    if(f == NULL)
        return 2;
    struct lexer *lexer = lexer_new(f);
    struct ast *ast;
    enum parser_status status = parse(&ast,lexer);
    if(status == PARSER_UNEXPECTED_TOKEN)
    {
        free(lexer->current_tok.value);
        lexer_free(lexer);
        free(ast->cat.u_simple_command->args); 
        free(ast->cat.u_simple_command);
        free(ast);
        fclose(f);
        return 0;
    }
    execute_ast(ast);
    free_ast(ast);
    lexer_free(lexer);
    fclose(f);
}
