#include <stdio.h>
#include <string.h>
#include "lexer.h"

int main()
{
    char *text = "a+qwer=2 a=2 _aasd=={} 45adfqwe=cvasd=";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token1 = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    struct token token3 = parse_input_for_tok(lexer);
    struct token token4 = parse_input_for_tok(lexer);
}
