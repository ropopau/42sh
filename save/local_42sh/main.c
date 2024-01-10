#include "mod_ast/parser.h"
#include "lexer/lexer.h"
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
    FILE *f = fopen("test", "r");
    struct lexer *lexer = lexer_new(f);
    struct ast *ast;
    enum parser_status status = parse(&ast,lexer);
    int i = 0;
    while(ast->cat.u_simple_com->args[i] != NULL)
    {
        printf("%s\n",ast->cat.u_simple_com->args[i]); 
        i += 1;
    }
    printf("taille: %d\n",ast->cat.u_simple_com->taille);
    i = 0;
    while(ast->cat.u_simple_com->args[i] != NULL)
    {
        free(ast->cat.u_simple_com->args[i]); 
        i += 1;
    }
    free(ast->cat.u_simple_com->args); 
    free(ast->cat.u_simple_com);
    free(ast);

}
