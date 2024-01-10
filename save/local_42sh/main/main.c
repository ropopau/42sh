#include "usage.h"
#include "lexer.h"
#include "token.h"

FILE* create_input(int,char *[]);

void my_print(FILE *file)
{
    fseek(file, SEEK_SET, 0);
    int c = fgetc(file);
    if (c == 0 || c == EOF)
    {
        printf("error ici\n");
        return;
    }

    while (c != EOF)
    {
        printf("char : %c\n", c);
        c = fgetc(file);
    }
}


int main(int argc, char *argv[])
{
    FILE *f = create_input(argc, argv);
    if (f == NULL)
    {
        return 2;
    }
    struct lexer *lexer = lexer_new(f);
    struct token token = parse_input_for_tok(lexer); 
    printf("%s\n%d\n%s\n", lexer->input, token.type, token.value);
    struct token token2 = parse_input_for_tok(lexer);
    printf("%s\n%d\n%s\n", lexer->input, token2.type, token2.value);
    struct token token3 = parse_input_for_tok(lexer);
    printf("%s\n%d\n%s\n", lexer->input, token3.type, token3.value);
    lexer_free(lexer);
    fclose(f);
}
