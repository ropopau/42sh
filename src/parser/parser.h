#ifndef PARSER_H
#define PARSER_H
#include "ast.h"
#include "../lexer/lexer.h"

enum parser_status
{
    PARSER_OK,
    PARSER_UNEXPECTED_TOKEN,
};


enum parser_status parse(struct ast **res,struct lexer*);
enum parser_status parse_list(struct ast **,struct lexer*);
enum parser_status parse_simple_command(struct ast **,struct lexer*);
enum parser_status parse_element(struct ast **,struct lexer*);


#endif //PARSER_H
