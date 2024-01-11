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

struct simple_command *create_simple_command(struct lexer *lexer);
void append_simple_command(struct simple_command *res,struct lexer *lexer);
<<<<<<< HEAD
=======
void free_simple_command(struct simple_command *res);
>>>>>>> 749e530 (fix: small issues and automake build)
struct list *create_list(void);
void append_list(struct list *list,struct ast*);
#endif //PARSER_H
