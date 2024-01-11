#include "eval/eval.h"
#include "parser/parser.h"
#include "lexer/lexer.h"
#include "usage/usage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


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
        free_ast(ast);
        lexer_free(lexer);
        fclose(f);
        return 2;
    }
    execute_ast(ast);
    free_ast(ast);
    lexer_free(lexer);
    fclose(f);
}
