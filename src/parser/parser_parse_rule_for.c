#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "parser.h"

enum parser_status parse_rule_for(struct ast **res, struct lexer *lexer, struct hash_map *vars)
{
    struct token token = lexer_peek(lexer);
    if (token.type == TOKEN_FOR)
    {
        lexer_pop(lexer);
        token = lexer_peek(lexer);
        if (token.type != TOKEN_OP 
                && token.type != TOKEN_PIPE 
                && token.type != TOKEN_BN 
                && token.type != TOKEN_PV 
                && token.type != TOKEN_REDIR 
                && token.type != TOKEN_EOF 
                && token.type != TOKEN_ERROR 
                && token.type != TOKEN_ASS_WORDS)
        {
            lexer_pop(lexer);
            *res = ast_new(u_for);
            struct pfor *new = create_for();
            new->name = lexer->current_tok.value;
            (*res)->cat.u_for = new;
            (*res)->type = u_for;
            token = lexer_peek(lexer);
            while (token.type == TOKEN_BN)
            {
                lexer_pop(lexer);
                token = lexer_peek(lexer);
            }
            if (token.type == TOKEN_WORDS)
            {
                lexer_pop(lexer);
                if (strcmp(lexer->current_tok.value, "in") == 0)
                {
                    token = lexer_peek(lexer);
                    struct ast *rtemp = ast_new(u_simple_command);
                    struct simple_command *n = create_simple_command(lexer);
                    (rtemp)->cat.u_simple_command = n;
                    (rtemp)->type = u_simple_command;
                    while (token.type != TOKEN_OP 
                            && token.type != TOKEN_PIPE 
                            && token.type != TOKEN_BN 
                            && token.type != TOKEN_PV 
                            && token.type != TOKEN_REDIR 
                            && token.type != TOKEN_EOF 
                            && token.type != TOKEN_ERROR 
                            && token.type != TOKEN_ASS_WORDS)
                    {
                        lexer_pop(lexer);
                        append_simple_command((rtemp)->cat.u_simple_command , lexer);
                        token = lexer_peek(lexer);
                    }
                    new->range = rtemp;
                    token = lexer_peek(lexer);
                    if (token.type == TOKEN_PV || token.type == TOKEN_BN)
                    {
                        lexer_pop(lexer);
                        token = lexer_peek(lexer);
                    }
                }
                else if (token.type == TOKEN_PV)
                {
                    lexer_pop(lexer);
                    token = lexer_peek(lexer);
                }
                while (token.type == TOKEN_BN)
                {
                    lexer_pop(lexer);
                    token = lexer_peek(lexer);
                }
                if (token.type == TOKEN_DO)
                {
                    lexer_pop(lexer);
                    struct ast *ttemp = NULL;
                    while (parse_compound_list(&ttemp, lexer, vars) == PARSER_OK)
                    {
                        new->pdo = ttemp;
                        token = lexer_peek(lexer);
                        if (token.type == TOKEN_DONE)
                        {
                            lexer_pop(lexer);
                            return PARSER_OK;
                        }
                    }
                }
            }
            free_for(new);
            free(*res);
        }
    }
    return PARSER_UNEXPECTED_TOKEN;
}
