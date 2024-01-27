
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

/*

    list    -> and_or { ';' and_or } [ ';' ] ;

*/

enum parser_status parse_list(struct ast **res, struct lexer *lexer,
                              struct hash_map *vars)
{
    struct ast *ltemp = NULL;
    if (parse_and_or(&ltemp, lexer, vars) == PARSER_OK)
    {
        *res = ast_new(u_list);
        struct list *list = create_list(); // create list
        (*res)->cat.u_list = list;
        (*res)->type = u_list;
        append_list(list, ltemp);
        struct token token = lexer_peek(lexer);
        while (token.type == TOKEN_PV)
        {
            lexer_pop(lexer);
            struct ast *rtemp = NULL;
            if (parse_and_or(&rtemp, lexer, vars) == PARSER_OK)
            {
                append_list(list, rtemp);
            }
            else
                return PARSER_OK;
            token = lexer_peek(lexer);
        }
        return PARSER_OK;
    }
    return PARSER_UNEXPECTED_TOKEN;
}
